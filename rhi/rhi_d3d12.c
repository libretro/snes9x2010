/* rhi_d3d12.c - the Direct3D 12 device of rhi.h.
 *
 * It goes as rhi_vulkan.c does: every frame has the next of a ring of slots, with
 * memory and a command list of its own, and one that the GPU has not done with is
 * never waited for.  The pictures are by the frontend's index where it has one
 * (version 2 of its interface), and then it is the frontend that says when one may be
 * drawn into again.
 *
 * The shader is DXIL from rhi/shaders/generated.  D3D12SerializeRootSignature is the
 * one thing that the frontend does not hand over, and comes from the d3d12.dll that
 * it has loaded; nothing links to it. */

#include <string.h>

#include <windows.h>
#include <d3d12.h>

#include <libretro.h>
#include <libretro_d3d12.h>

#include "rhi.h"
#include "shaders/generated/dxil/ppu_comp.h"

#define SLOTS	5
/* more than any frontend has indices for */
#define PICTURES	8

/* These functions return a struct.  In C the headers of Windows have them as if it
 * was in registers, and it is by a pointer that goes after the object. */
typedef D3D12_CPU_DESCRIPTOR_HANDLE *(STDMETHODCALLTYPE *heap_cpu_t) (ID3D12DescriptorHeap *, D3D12_CPU_DESCRIPTOR_HANDLE *);
typedef D3D12_GPU_DESCRIPTOR_HANDLE *(STDMETHODCALLTYPE *heap_gpu_t) (ID3D12DescriptorHeap *, D3D12_GPU_DESCRIPTOR_HANDLE *);

typedef HRESULT (WINAPI *serialize_t) (const D3D12_ROOT_SIGNATURE_DESC *, D3D_ROOT_SIGNATURE_VERSION, ID3DBlob **, ID3DBlob **);

static const GUID	iid_resource  = { 0x696442be, 0xa72e, 0x4059, { 0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad } };
static const GUID	iid_fence     = { 0x0a753dcf, 0xc4d8, 0x4b91, { 0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76 } };
static const GUID	iid_allocator = { 0x6102dee4, 0xaf59, 0x4b09, { 0xb9, 0x99, 0xb4, 0x4d, 0x73, 0xf0, 0x9b, 0x24 } };
static const GUID	iid_list      = { 0x5b160d0f, 0xac1b, 0x4185, { 0x8b, 0xa8, 0xb3, 0xae, 0x42, 0xa5, 0xa4, 0x55 } };
static const GUID	iid_heap      = { 0x8efb471d, 0x616c, 0x4f49, { 0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51 } };
static const GUID	iid_signature = { 0xc54a6b66, 0x72df, 0x4ee8, { 0x8b, 0xe5, 0xa9, 0x46, 0xa1, 0x42, 0x92, 0x14 } };
static const GUID	iid_pipeline  = { 0x765a30f3, 0xf624, 0x4c6f, { 0xa8, 0x28, 0xac, 0xe9, 0x48, 0x62, 0x24, 0x45 } };

struct slot
{
	/* written here, and read by the shader from its own memory */
	ID3D12Resource	*upload, *data;
	uint32_t	*mapped;
	ID3D12CommandAllocator	*allocator;
	UINT64	value;		/* of the fence, once the GPU has done with it */
};

struct picture
{
	ID3D12Resource	*texture;
	unsigned	width, height;
	UINT64	value;
};

static retro_environment_t	environ_cb;
static struct retro_hw_render_callback	hw;
static struct retro_hw_render_context_negotiation_interface_d3d12	negotiation;
static const struct retro_hw_render_interface_d3d12	*frontend;	/* NULL without a context */
static ID3D12Device	*device;
static ID3D12RootSignature	*signature;
static ID3D12PipelineState	*pipeline;
static ID3D12DescriptorHeap	*views;		/* one for each picture */
static ID3D12GraphicsCommandList	*commands;
static ID3D12Fence	*fence;
static UINT64	submitted;			/* the fence's last value */
static D3D12_CPU_DESCRIPTOR_HANDLE	views_cpu;
static D3D12_GPU_DESCRIPTOR_HANDLE	views_gpu;
static UINT	view_size;
static struct slot	slots[SLOTS];
static struct picture	pictures[PICTURES];
static unsigned	next_slot;
static int	indexed;			/* the frontend says which picture */

#define RELEASE(X) \
	do { if (X) { (X)->lpVtbl->Release(X); (X) = NULL; } } while (0)

static int resource_make (ID3D12Resource **out, D3D12_HEAP_TYPE where, const D3D12_RESOURCE_DESC *desc, D3D12_RESOURCE_STATES state)
{
	D3D12_HEAP_PROPERTIES	heap;

	heap.Type                 = where;
	heap.CPUPageProperty      = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heap.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heap.CreationNodeMask     = 0;
	heap.VisibleNodeMask      = 0;
	return SUCCEEDED(device->lpVtbl->CreateCommittedResource(device, &heap, D3D12_HEAP_FLAG_NONE, desc, state, NULL,
		&iid_resource, (void **) out));
}

static int buffer_make (ID3D12Resource **out, D3D12_HEAP_TYPE where, D3D12_RESOURCE_STATES state)
{
	D3D12_RESOURCE_DESC	desc;

	desc.Dimension          = D3D12_RESOURCE_DIMENSION_BUFFER;
	desc.Alignment          = 0;
	desc.Width              = S9xRhiFrameWords * sizeof(uint32_t);
	desc.Height             = 1;
	desc.DepthOrArraySize   = 1;
	desc.MipLevels          = 1;
	desc.Format             = DXGI_FORMAT_UNKNOWN;
	desc.SampleDesc.Count   = 1;
	desc.SampleDesc.Quality = 0;
	desc.Layout             = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	desc.Flags              = D3D12_RESOURCE_FLAG_NONE;
	return resource_make(out, where, &desc, state);
}

static int picture_make (unsigned index, unsigned width, unsigned height)
{
	struct picture	*p = &pictures[index];
	D3D12_RESOURCE_DESC	desc;
	D3D12_UNORDERED_ACCESS_VIEW_DESC	view;
	D3D12_CPU_DESCRIPTOR_HANDLE	at;

	desc.Dimension          = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	desc.Alignment          = 0;
	desc.Width              = width;
	desc.Height             = height;
	desc.DepthOrArraySize   = 1;
	desc.MipLevels          = 1;
	desc.Format             = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count   = 1;
	desc.SampleDesc.Quality = 0;
	desc.Layout             = D3D12_TEXTURE_LAYOUT_UNKNOWN;
	desc.Flags              = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
	RELEASE(p->texture);
	p->width = p->height = 0;
	if (!resource_make(&p->texture, D3D12_HEAP_TYPE_DEFAULT, &desc, frontend->required_state))
		return FALSE;
	p->width  = width;
	p->height = height;

	view.Format               = DXGI_FORMAT_R8G8B8A8_UNORM;
	view.ViewDimension        = D3D12_UAV_DIMENSION_TEXTURE2D;
	view.Texture2D.MipSlice   = 0;
	view.Texture2D.PlaneSlice = 0;
	at.ptr                    = views_cpu.ptr + index * view_size;
	device->lpVtbl->CreateUnorderedAccessView(device, p->texture, NULL, &view, at);
	return TRUE;
}

/* What the shader reads is by its bindings: the numbers in b1, the frame in t0, and
 * the picture is u1. */
static int pipeline_make (void)
{
	const HMODULE	dll = LoadLibraryA("d3d12.dll");
	const serialize_t	serialize = dll ? (serialize_t) (void *) GetProcAddress(dll, "D3D12SerializeRootSignature") : NULL;
	D3D12_DESCRIPTOR_RANGE	range;
	D3D12_ROOT_PARAMETER	params[3];
	D3D12_ROOT_SIGNATURE_DESC	whole;
	D3D12_COMPUTE_PIPELINE_STATE_DESC	desc;
	ID3DBlob	*blob = NULL, *error = NULL;
	int	made;

	range.RangeType                         = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
	range.NumDescriptors                    = 1;
	range.BaseShaderRegister                = 1;
	range.RegisterSpace                     = 0;
	range.OffsetInDescriptorsFromTableStart = 0;
	params[0].ParameterType                       = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
	params[0].Constants.ShaderRegister            = 1;
	params[0].Constants.RegisterSpace             = 0;
	params[0].Constants.Num32BitValues            = 4;
	params[0].ShaderVisibility                    = D3D12_SHADER_VISIBILITY_ALL;
	params[1].ParameterType                       = D3D12_ROOT_PARAMETER_TYPE_SRV;
	params[1].Descriptor.ShaderRegister           = 0;
	params[1].Descriptor.RegisterSpace            = 0;
	params[1].ShaderVisibility                    = D3D12_SHADER_VISIBILITY_ALL;
	params[2].ParameterType                       = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
	params[2].DescriptorTable.NumDescriptorRanges = 1;
	params[2].DescriptorTable.pDescriptorRanges   = &range;
	params[2].ShaderVisibility                    = D3D12_SHADER_VISIBILITY_ALL;
	whole.NumParameters     = 3;
	whole.pParameters       = params;
	whole.NumStaticSamplers = 0;
	whole.pStaticSamplers   = NULL;
	whole.Flags             = D3D12_ROOT_SIGNATURE_FLAG_NONE;
	made = serialize && SUCCEEDED(serialize(&whole, D3D_ROOT_SIGNATURE_VERSION_1, &blob, &error))
		&& SUCCEEDED(device->lpVtbl->CreateRootSignature(device, 0, blob->lpVtbl->GetBufferPointer(blob),
			blob->lpVtbl->GetBufferSize(blob), &iid_signature, (void **) &signature));
	RELEASE(blob);
	RELEASE(error);
	if (dll)
		FreeLibrary(dll);
	if (!made)
		return FALSE;

	desc.pRootSignature                  = signature;
	desc.CS.pShaderBytecode              = dxil_ppu_comp;
	desc.CS.BytecodeLength               = sizeof(dxil_ppu_comp);
	desc.NodeMask                        = 0;
	desc.CachedPSO.pCachedBlob           = NULL;
	desc.CachedPSO.CachedBlobSizeInBytes = 0;
	desc.Flags                           = D3D12_PIPELINE_STATE_FLAG_NONE;
	return SUCCEEDED(device->lpVtbl->CreateComputePipelineState(device, &desc, &iid_pipeline, (void **) &pipeline));
}

static int views_make (void)
{
	D3D12_DESCRIPTOR_HEAP_DESC	desc;

	desc.Type           = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
	desc.NumDescriptors = PICTURES;
	desc.Flags          = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
	desc.NodeMask       = 0;
	if (FAILED(device->lpVtbl->CreateDescriptorHeap(device, &desc, &iid_heap, (void **) &views)))
		return FALSE;
	((heap_cpu_t) (void *) views->lpVtbl->GetCPUDescriptorHandleForHeapStart)(views, &views_cpu);
	((heap_gpu_t) (void *) views->lpVtbl->GetGPUDescriptorHandleForHeapStart)(views, &views_gpu);
	view_size = device->lpVtbl->GetDescriptorHandleIncrementSize(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	return TRUE;
}

static int slot_make (struct slot *s)
{
	D3D12_RANGE	none;

	/* nothing is read there */
	none.Begin = 0;
	none.End   = 0;
	return buffer_make(&s->upload, D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ)
		&& buffer_make(&s->data, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON)
		&& SUCCEEDED(s->upload->lpVtbl->Map(s->upload, 0, &none, (void **) &s->mapped))
		&& SUCCEEDED(device->lpVtbl->CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_DIRECT, &iid_allocator,
			(void **) &s->allocator));
}

static void context_destroy (void)
{
	int	i;

	S9xRhiFrameLost();
	if (!frontend)
		return;
	/* All that was handed to the queue before this, by the frontend too.  Without an
	   event it returns when that is so. */
	if (fence && SUCCEEDED(frontend->queue->lpVtbl->Signal(frontend->queue, fence, submitted + 1)))
		fence->lpVtbl->SetEventOnCompletion(fence, submitted + 1, NULL);
	for (i = 0; i < SLOTS; i++)
	{
		RELEASE(slots[i].upload);
		RELEASE(slots[i].data);
		RELEASE(slots[i].allocator);
	}
	for (i = 0; i < PICTURES; i++)
		RELEASE(pictures[i].texture);
	memset(slots, 0, sizeof(slots));
	memset(pictures, 0, sizeof(pictures));
	RELEASE(commands);
	RELEASE(views);
	RELEASE(pipeline);
	RELEASE(signature);
	RELEASE(fence);
	frontend = NULL;
	device   = NULL;
}

static void context_reset (void)
{
	const struct retro_hw_render_interface	*found = NULL;
	int	i, all;

	/* there can be one without the other before it having been taken down */
	context_destroy();
	if (!environ_cb(RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE, (void *) &found) || !found
			|| found->interface_type != RETRO_HW_RENDER_INTERFACE_D3D12
			|| found->interface_version < RETRO_HW_RENDER_INTERFACE_D3D12_VERSION
			|| found->interface_version > RETRO_HW_RENDER_INTERFACE_D3D12_VERSION_2)
		return;
	frontend = (const struct retro_hw_render_interface_d3d12 *) found;
	device   = frontend->device;
	indexed  = frontend->interface_version >= RETRO_HW_RENDER_INTERFACE_D3D12_VERSION_2;
	if (indexed && frontend->get_sync_index_mask(frontend->handle) >> PICTURES)
		indexed = FALSE;
	submitted = 0;
	all = SUCCEEDED(device->lpVtbl->CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &iid_fence, (void **) &fence))
		&& pipeline_make() && views_make();
	for (i = 0; all && i < SLOTS; i++)
		all = slot_make(&slots[i]);
	/* it is made open */
	all = all && SUCCEEDED(device->lpVtbl->CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, slots[0].allocator,
			pipeline, &iid_list, (void **) &commands))
		&& SUCCEEDED(commands->lpVtbl->Close(commands));
	next_slot = 0;
	if (!all)
		context_destroy();
}

static int d3d12_init (retro_environment_t environ_from)
{
	struct retro_hw_render_context_negotiation_interface	probe;

	environ_cb = environ_from;
	memset(&hw, 0, sizeof(hw));
	hw.context_type    = RETRO_HW_CONTEXT_D3D12;
	hw.version_major   = 12;
	hw.context_reset   = context_reset;
	hw.context_destroy = context_destroy;
	hw.cache_context   = false;
	if (!environ_cb(RETRO_ENVIRONMENT_SET_HW_RENDER, &hw))
		return FALSE;
	/* Version 2, where the frontend has it, has the picture shown from where it was
	   drawn.  With version 1 the frontend copies it. */
	probe.interface_type    = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D12;
	probe.interface_version = 0;
	if (environ_cb(RETRO_ENVIRONMENT_GET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_SUPPORT, &probe) && probe.interface_version >= 1)
	{
		negotiation.interface_type               = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D12;
		negotiation.interface_version            = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D12_VERSION;
		negotiation.max_render_interface_version = RETRO_HW_RENDER_INTERFACE_D3D12_VERSION_2;
		environ_cb(RETRO_ENVIRONMENT_SET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE, &negotiation);
	}
	return TRUE;
}

static void d3d12_deinit (void)
{
	/* the frontend takes the context down, before or after this */
}

static uint32_t *d3d12_frame_begin (void)
{
	const struct slot	*s = &slots[next_slot];

	if (!frontend || fence->lpVtbl->GetCompletedValue(fence) < s->value)
		return NULL;
	return s->mapped;
}

static void barrier (ID3D12Resource *of, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to)
{
	D3D12_RESOURCE_BARRIER	b;

	b.Type                   = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
	b.Flags                  = D3D12_RESOURCE_BARRIER_FLAG_NONE;
	b.Transition.pResource   = of;
	b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
	b.Transition.StateBefore = from;
	b.Transition.StateAfter  = to;
	commands->lpVtbl->ResourceBarrier(commands, 1, &b);
}

static int d3d12_frame_end (const struct rhi_picture *picture)
{
	struct slot	*s = &slots[next_slot];
	struct picture	*p;
	ID3D12CommandList	*list;
	D3D12_GPU_DESCRIPTOR_HANDLE	view;
	unsigned	index = next_slot;

	if (!frontend)
		return FALSE;
	if (indexed)
	{
		index = frontend->get_sync_index(frontend->handle);
		if (index >= PICTURES)
			return FALSE;
		frontend->wait_sync_index(frontend->handle);
	}
	p = &pictures[index];
	if (p->width != picture->width || p->height != picture->height)
	{
		/* The frontend's copy of it is on the queue before the next frame that
		   was drawn. */
		if (!indexed && p->texture && submitted > p->value
				&& fence->lpVtbl->GetCompletedValue(fence) <= p->value)
			return FALSE;
		if (!picture_make(index, picture->width, picture->height))
			return FALSE;
	}
	if (FAILED(s->allocator->lpVtbl->Reset(s->allocator))
			|| FAILED(commands->lpVtbl->Reset(commands, s->allocator, pipeline)))
		return FALSE;

	/* A buffer is in no state between two submissions, and the copy is a state that
	   it goes to from there by itself. */
	commands->lpVtbl->CopyBufferRegion(commands, s->data, 0, s->upload, 0, (UINT64) picture->words * sizeof(uint32_t));
	barrier(s->data, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
	barrier(p->texture, frontend->required_state, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
	commands->lpVtbl->SetDescriptorHeaps(commands, 1, &views);
	commands->lpVtbl->SetComputeRootSignature(commands, signature);
	commands->lpVtbl->SetComputeRoot32BitConstants(commands, 0, 4, picture->constants, 0);
	commands->lpVtbl->SetComputeRootShaderResourceView(commands, 1, s->data->lpVtbl->GetGPUVirtualAddress(s->data));
	view.ptr = views_gpu.ptr + index * view_size;
	commands->lpVtbl->SetComputeRootDescriptorTable(commands, 2, view);
	commands->lpVtbl->Dispatch(commands, (picture->width + 7) / 8, (picture->height + 7) / 8, 1);
	barrier(p->texture, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, frontend->required_state);
	if (FAILED(commands->lpVtbl->Close(commands)))
		return FALSE;

	list = (ID3D12CommandList *) commands;
	frontend->queue->lpVtbl->ExecuteCommandLists(frontend->queue, 1, &list);
	submitted++;
	s->value = submitted;
	p->value = submitted;
	if (FAILED(frontend->queue->lpVtbl->Signal(frontend->queue, fence, submitted)))
		return FALSE;
	if (indexed)
		frontend->set_texture_fenced(frontend->handle, p->texture, DXGI_FORMAT_R8G8B8A8_UNORM, fence, submitted);
	else
		frontend->set_texture(frontend->handle, p->texture, DXGI_FORMAT_R8G8B8A8_UNORM);
	next_slot = (next_slot + 1) % SLOTS;
	return TRUE;
}

const struct rhi_device	rhi_d3d12 =
{
	"d3d12",
	d3d12_init,
	d3d12_deinit,
	d3d12_frame_begin,
	d3d12_frame_end
};
