/* rhi_d3d11.c - the Direct3D 11 device of rhi.h.
 *
 * A pixel shader draws the picture with one triangle, so that feature level 10.0 will
 * do.  The frame is written to a dynamic buffer, which the driver has as many of as it
 * needs, and the GPU copies it to its own memory, where the shader reads it as texels.
 *
 * With version 2 of the frontend's interface the context is only used between its
 * lock and unlock, and the picture is the texture of its index; with version 1 it is
 * what the pixel shader's first slot has.  Nothing is taken for granted about the
 * context's state.
 *
 * The shaders are DXBC from rhi/shaders/generated, and nothing links to Direct3D. */

#include <string.h>

#include <windows.h>
#include <d3d11.h>

#include <libretro.h>
#include <libretro_d3d11.h>

#include "rhi.h"
#include "shaders/generated/dxbc/ppu_vert.h"
#include "shaders/generated/dxbc/ppu_frag.h"

/* more than any frontend has indices for */
#define PICTURES	8

struct picture
{
	ID3D11Texture2D	*texture;
	ID3D11RenderTargetView	*target;
	ID3D11ShaderResourceView	*view;
	unsigned	width, height;
};

static retro_environment_t	environ_cb;
static struct retro_hw_render_callback	hw;
static struct retro_hw_render_context_negotiation_interface_d3d11	negotiation;
static const struct retro_hw_render_interface_d3d11	*frontend;	/* NULL without a context */
static ID3D11Device	*device;
static ID3D11DeviceContext	*context;
static ID3D11VertexShader	*vertex;
static ID3D11PixelShader	*pixel;
static ID3D11RasterizerState	*raster;
static ID3D11Buffer	*constants;
static ID3D11Buffer	*upload, *data;		/* written here, and read by the shader */
static ID3D11ShaderResourceView	*data_view;
static struct picture	pictures[PICTURES];
static uint32_t	*mapped;			/* upload, between the begin and the end of a frame */
static int	turns;				/* the context is shared with the frontend */

#define RELEASE(X) \
	do { if (X) { (X)->lpVtbl->Release(X); (X) = NULL; } } while (0)

static void context_take (void)
{
	if (turns)
		frontend->lock_context(frontend->handle);
}

static void context_give (void)
{
	if (turns)
		frontend->unlock_context(frontend->handle);
}

static int buffer_make (ID3D11Buffer **out, UINT size, D3D11_USAGE usage, UINT bind, UINT access)
{
	D3D11_BUFFER_DESC	desc;

	desc.ByteWidth           = size;
	desc.Usage               = usage;
	desc.BindFlags           = bind;
	desc.CPUAccessFlags      = access;
	desc.MiscFlags           = 0;
	desc.StructureByteStride = 0;
	return SUCCEEDED(device->lpVtbl->CreateBuffer(device, &desc, NULL, out));
}

static void picture_free (struct picture *p)
{
	RELEASE(p->view);
	RELEASE(p->target);
	RELEASE(p->texture);
	p->width  = 0;
	p->height = 0;
}

static int picture_make (struct picture *p, unsigned width, unsigned height)
{
	D3D11_TEXTURE2D_DESC	desc;

	picture_free(p);
	desc.Width              = width;
	desc.Height             = height;
	desc.MipLevels          = 1;
	desc.ArraySize          = 1;
	desc.Format             = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count   = 1;
	desc.SampleDesc.Quality = 0;
	desc.Usage              = D3D11_USAGE_DEFAULT;
	desc.BindFlags          = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags     = 0;
	desc.MiscFlags          = 0;
	if (FAILED(device->lpVtbl->CreateTexture2D(device, &desc, NULL, &p->texture))
			|| FAILED(device->lpVtbl->CreateRenderTargetView(device, (ID3D11Resource *) p->texture, NULL, &p->target))
			|| FAILED(device->lpVtbl->CreateShaderResourceView(device, (ID3D11Resource *) p->texture, NULL, &p->view)))
	{
		picture_free(p);
		return FALSE;
	}
	p->width  = width;
	p->height = height;
	return TRUE;
}

/* What the shader reads is by its bindings: the numbers in b1, and the frame in t0. */
static int all_make (void)
{
	D3D11_RASTERIZER_DESC	r;
	D3D11_SHADER_RESOURCE_VIEW_DESC	v;

	r.FillMode              = D3D11_FILL_SOLID;
	r.CullMode              = D3D11_CULL_NONE;
	r.FrontCounterClockwise = FALSE;
	r.DepthBias             = 0;
	r.DepthBiasClamp        = 0.0f;
	r.SlopeScaledDepthBias  = 0.0f;
	r.DepthClipEnable       = TRUE;
	r.ScissorEnable         = FALSE;
	r.MultisampleEnable     = FALSE;
	r.AntialiasedLineEnable = FALSE;
	v.Format              = DXGI_FORMAT_R32_UINT;
	v.ViewDimension       = D3D11_SRV_DIMENSION_BUFFER;
	v.Buffer.FirstElement = 0;
	v.Buffer.NumElements  = S9xRhiFrameWords;
	return SUCCEEDED(device->lpVtbl->CreateVertexShader(device, dxbc_ppu_vert, sizeof(dxbc_ppu_vert), NULL, &vertex))
		&& SUCCEEDED(device->lpVtbl->CreatePixelShader(device, dxbc_ppu_frag, sizeof(dxbc_ppu_frag), NULL, &pixel))
		&& SUCCEEDED(device->lpVtbl->CreateRasterizerState(device, &r, &raster))
		&& buffer_make(&constants, 4 * sizeof(uint32_t), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0)
		/* it is never bound, but a dynamic one has to say that it can be */
		&& buffer_make(&upload, S9xRhiFrameWords * sizeof(uint32_t), D3D11_USAGE_DYNAMIC, D3D11_BIND_SHADER_RESOURCE, D3D11_CPU_ACCESS_WRITE)
		&& buffer_make(&data, S9xRhiFrameWords * sizeof(uint32_t), D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0)
		&& SUCCEEDED(device->lpVtbl->CreateShaderResourceView(device, (ID3D11Resource *) data, &v, &data_view));
}

static void context_destroy (void)
{
	int	i;

	S9xRhiFrameLost();
	if (!frontend)
		return;
	context_take();
	if (mapped)
		context->lpVtbl->Unmap(context, (ID3D11Resource *) upload, 0);
	mapped = NULL;
	for (i = 0; i < PICTURES; i++)
		picture_free(&pictures[i]);
	RELEASE(data_view);
	RELEASE(data);
	RELEASE(upload);
	RELEASE(constants);
	RELEASE(raster);
	RELEASE(pixel);
	RELEASE(vertex);
	context_give();
	frontend = NULL;
	context  = NULL;
	device   = NULL;
}

static void context_reset (void)
{
	const struct retro_hw_render_interface	*found = NULL;

	/* there can be one without the other before it having been taken down */
	context_destroy();
	if (!environ_cb(RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE, (void *) &found) || !found
			|| found->interface_type != RETRO_HW_RENDER_INTERFACE_D3D11
			|| found->interface_version < RETRO_HW_RENDER_INTERFACE_D3D11_VERSION
			|| found->interface_version > RETRO_HW_RENDER_INTERFACE_D3D11_VERSION_2)
		return;
	frontend = (const struct retro_hw_render_interface_d3d11 *) found;
	device   = frontend->device;
	context  = frontend->context;
	turns    = frontend->interface_version >= RETRO_HW_RENDER_INTERFACE_D3D11_VERSION_2;
	if (!all_make())
		context_destroy();
}

static int d3d11_init (retro_environment_t environ_from)
{
	struct retro_hw_render_context_negotiation_interface	probe;

	environ_cb = environ_from;
	memset(&hw, 0, sizeof(hw));
	hw.context_type    = RETRO_HW_CONTEXT_D3D11;
	hw.version_major   = 11;
	hw.context_reset   = context_reset;
	hw.context_destroy = context_destroy;
	hw.cache_context   = false;
	if (!environ_cb(RETRO_ENVIRONMENT_SET_HW_RENDER, &hw))
		return FALSE;
	probe.interface_type    = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D11;
	probe.interface_version = 0;
	if (environ_cb(RETRO_ENVIRONMENT_GET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_SUPPORT, &probe) && probe.interface_version >= 1)
	{
		negotiation.interface_type               = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D11;
		negotiation.interface_version            = RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_D3D11_VERSION;
		negotiation.max_render_interface_version = RETRO_HW_RENDER_INTERFACE_D3D11_VERSION_2;
		environ_cb(RETRO_ENVIRONMENT_SET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE, &negotiation);
	}
	return TRUE;
}

static void d3d11_deinit (void)
{
	/* the frontend takes the context down, before or after this */
}

static uint32_t *d3d11_frame_begin (void)
{
	D3D11_MAPPED_SUBRESOURCE	at;

	/* a frame can begin again without having ended */
	if (!frontend || mapped)
		return mapped;
	context_take();
	if (SUCCEEDED(context->lpVtbl->Map(context, (ID3D11Resource *) upload, 0, D3D11_MAP_WRITE_DISCARD, 0, &at)))
		mapped = (uint32_t *) at.pData;
	context_give();
	return mapped;
}

static int d3d11_frame_end (const struct rhi_picture *picture)
{
	struct picture	*p;
	D3D11_BOX	box;
	D3D11_VIEWPORT	port;
	ID3D11RenderTargetView	*no_target = NULL;
	unsigned	index = 0;
	int	made;

	if (!frontend || !mapped)
		return FALSE;
	if (turns)
	{
		index = frontend->get_sync_index(frontend->handle);
		frontend->wait_sync_index(frontend->handle);
	}
	context_take();
	context->lpVtbl->Unmap(context, (ID3D11Resource *) upload, 0);
	mapped = NULL;
	p      = &pictures[index % PICTURES];
	made   = index < PICTURES && ((p->width == picture->width && p->height == picture->height)
		|| picture_make(p, picture->width, picture->height));
	if (!made)
	{
		context_give();
		return FALSE;
	}

	box.left        = 0;
	box.top         = 0;
	box.front       = 0;
	box.right       = picture->words * sizeof(uint32_t);
	box.bottom      = 1;
	box.back        = 1;
	port.TopLeftX   = 0.0f;
	port.TopLeftY   = 0.0f;
	port.Width      = (float) picture->width;
	port.Height     = (float) picture->height;
	port.MinDepth   = 0.0f;
	port.MaxDepth   = 1.0f;
	context->lpVtbl->CopySubresourceRegion(context, (ID3D11Resource *) data, 0, 0, 0, 0, (ID3D11Resource *) upload, 0, &box);
	context->lpVtbl->UpdateSubresource(context, (ID3D11Resource *) constants, 0, NULL, picture->constants, 0, 0);
	context->lpVtbl->OMSetRenderTargets(context, 1, &p->target, NULL);
	context->lpVtbl->OMSetBlendState(context, NULL, NULL, 0xffffffff);
	context->lpVtbl->OMSetDepthStencilState(context, NULL, 0);
	context->lpVtbl->RSSetState(context, raster);
	context->lpVtbl->RSSetViewports(context, 1, &port);
	context->lpVtbl->IASetInputLayout(context, NULL);
	context->lpVtbl->IASetPrimitiveTopology(context, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	context->lpVtbl->VSSetShader(context, vertex, NULL, 0);
	if (frontend->featureLevel >= D3D_FEATURE_LEVEL_11_0)
	{
		context->lpVtbl->HSSetShader(context, NULL, NULL, 0);
		context->lpVtbl->DSSetShader(context, NULL, NULL, 0);
	}
	context->lpVtbl->GSSetShader(context, NULL, NULL, 0);
	context->lpVtbl->PSSetShader(context, pixel, NULL, 0);
	context->lpVtbl->PSSetConstantBuffers(context, 1, 1, &constants);
	context->lpVtbl->PSSetShaderResources(context, 0, 1, &data_view);
	context->lpVtbl->Draw(context, 3, 0);
	context->lpVtbl->OMSetRenderTargets(context, 1, &no_target, NULL);
	if (turns)
		frontend->set_texture(frontend->handle, p->texture);
	else
		context->lpVtbl->PSSetShaderResources(context, 0, 1, &p->view);
	context_give();
	return TRUE;
}

const struct rhi_device	rhi_d3d11 =
{
	"d3d11",
	d3d11_init,
	d3d11_deinit,
	d3d11_frame_begin,
	d3d11_frame_end
};
