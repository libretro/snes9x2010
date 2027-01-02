/* rhi_test.c - the picture of the GPU against that of the software renderer.
 *
 * Runs a ROM on two copies of the core, one drawing in software and one on a device
 * of Vulkan, or of Direct3D 12 or 11 on Windows, and compares every picture, pixel by
 * pixel.  At 1x the two have to be the same.  It is a frontend without a window, so
 * that Mesa's llvmpipe will do, and for Direct3D Wine with vkd3d-proton and DXVK on
 * that; no API is linked.
 *
 *   cc -O2 -o rhi_test tools/rhi_test.c -Irhi/include \
 *      -Ilibretro/libretro-common/include -ldl
 *   ./rhi_test snes9x2010_libretro.so game.sfc [frames [from [scale [out.ppm]]]]
 *
 *   x86_64-w64-mingw32-gcc -O2 -o rhi_test.exe tools/rhi_test.c \
 *      -Ilibretro/libretro-common/include
 *
 * From frame from on they are compared.  With a scale there is nothing to compare,
 * and the last picture is written to out.ppm; but with RHI_SUPERFX=1 the software
 * renderer has the SuperFX's polygons at that scale, which have to be the same.  RHI_VALIDATE=1 has the validation
 * layers look on, RHI_BLEND=1 is the option for blending pseudo-hires,
 * RHI_SWITCH=30 has another scale every 30 frames, with a scale given,
 * RHI_INTERFACE_1=1 a frontend with only version 1 of the Direct3D interfaces,
 * and RHI_D3D11=1 has Direct3D 11, with RHI_LEVEL_10=1 at feature level 10.0.
 * The state has to be the same in the end, too.  Prints the first differences and
 * exits non-zero on any; a core built with -DS9X_RHI_STATS says how many of the lines
 * were the GPU's. */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#include <d3d12.h>
#include <d3d11.h>
#include <d3d12sdklayers.h>
#else
#include <dlfcn.h>
#include <unistd.h>
#endif

#include <libretro.h>
#if defined(_WIN32)
#include <libretro_d3d12.h>
#include <libretro_d3d11.h>
static int eleven;
#define RENDERER (eleven ? "d3d11" : "d3d12")
#define CONTEXT (eleven ? RETRO_HW_CONTEXT_D3D11 : RETRO_HW_CONTEXT_D3D12)
#define dlopen(path, flags) ((void *) LoadLibraryA(path))
#define dlsym(lib, name) ((void *) GetProcAddress((HMODULE) (lib), name))
#define dlerror() "LoadLibrary"
#else
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <libretro_vulkan.h>
#define RENDERER "vulkan"
#define CONTEXT RETRO_HW_CONTEXT_VULKAN
#endif

#define MOST_W 2048
#define MOST_H 2048

struct core
{
   void *lib;
   int   gpu;
   void (*run)(void);
   void (*unload)(void);
   void (*deinit)(void);
   struct retro_hw_render_callback hw;
   unsigned  w, h;
   int       fresh;
   uint32_t *picture;      /* 0xBBGGRR */
};

static struct core  cores[2];
static struct core *now;
static unsigned     frame_at;
static const char  *scale_option = "1x";
static int          complaints;
static unsigned     switch_each;

static void fail(const char *why)
{
   fprintf(stderr, "%s\n", why);
   exit(2);
}

#if !defined(_WIN32)
/* Vulkan */
static PFN_vkGetInstanceProcAddr gipa;
static PFN_vkGetDeviceProcAddr   gdpa;
static VkInstance       instance;
static VkPhysicalDevice gpu;
static VkDevice         device;
static VkQueue          queue;
static VkCommandPool    pool;
static VkCommandBuffer  commands;
static VkBuffer         back;
static VkDeviceMemory   back_memory;
static uint32_t        *back_mapped;
static unsigned         family;
static struct retro_vulkan_image shown;
static struct retro_hw_render_interface_vulkan lent;

#define I(name) PFN_##name name = (PFN_##name) gipa(instance, #name)
#define D(name) PFN_##name name = (PFN_##name) gdpa(device, #name)

static VKAPI_ATTR VkBool32 VKAPI_CALL complain(VkDebugReportFlagsEXT flags, VkDebugReportObjectTypeEXT type,
      uint64_t object, size_t location, int32_t code, const char *prefix, const char *message, void *user)
{
   if (complaints++ < 10)
      fprintf(stderr, "validation: %s\n", message);
   return VK_FALSE;
}

static void set_image(void *handle, const struct retro_vulkan_image *image, uint32_t n,
      const VkSemaphore *semaphores, uint32_t family_from)
{
   shown = *image;
}
static uint32_t sync_index(void *handle) { return 0; }
static uint32_t sync_mask(void *handle)  { return 1; }
static void set_commands(void *handle, uint32_t n, const VkCommandBuffer *c) { }
static void nothing(void *handle) { }
static void set_signal(void *handle, VkSemaphore s) { }

static void context_start(void)
{
   static const char *layers[]     = { "VK_LAYER_KHRONOS_validation" };
   static const char *extensions[] = { "VK_EXT_debug_report" };
   const int  validate = getenv("RHI_VALIDATE") != NULL;
   const float one = 1.0f;
   VkApplicationInfo app;
   VkInstanceCreateInfo ii;
   VkDeviceQueueCreateInfo qi;
   VkDeviceCreateInfo di;
   VkQueueFamilyProperties families[16];
   uint32_t n = 1, i;
   void *lib = dlopen("libvulkan.so.1", RTLD_NOW);

   if (!lib)
      fail("no libvulkan");
   *(void **) &gipa = dlsym(lib, "vkGetInstanceProcAddr");
   memset(&app, 0, sizeof(app));
   memset(&ii, 0, sizeof(ii));
   memset(&qi, 0, sizeof(qi));
   memset(&di, 0, sizeof(di));
   app.sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO;
   app.apiVersion = VK_API_VERSION_1_0;
   ii.sType       = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
   ii.pApplicationInfo = &app;
   if (validate)
   {
      ii.enabledLayerCount       = 1;
      ii.ppEnabledLayerNames     = layers;
      ii.enabledExtensionCount   = 1;
      ii.ppEnabledExtensionNames = extensions;
   }
   {
      I(vkCreateInstance);
      if (vkCreateInstance(&ii, NULL, &instance) != VK_SUCCESS)
         fail("no instance");
   }
   if (validate)
   {
      VkDebugReportCallbackCreateInfoEXT ci;
      VkDebugReportCallbackEXT cb;
      I(vkCreateDebugReportCallbackEXT);
      memset(&ci, 0, sizeof(ci));
      ci.sType       = VK_STRUCTURE_TYPE_DEBUG_REPORT_CALLBACK_CREATE_INFO_EXT;
      ci.flags       = VK_DEBUG_REPORT_ERROR_BIT_EXT | VK_DEBUG_REPORT_WARNING_BIT_EXT;
      ci.pfnCallback = complain;
      vkCreateDebugReportCallbackEXT(instance, &ci, NULL, &cb);
   }
   {
      I(vkEnumeratePhysicalDevices);
      I(vkGetPhysicalDeviceQueueFamilyProperties);
      I(vkCreateDevice);
      *(void **) &gdpa = (void *) gipa(instance, "vkGetDeviceProcAddr");
      vkEnumeratePhysicalDevices(instance, &n, &gpu);
      if (!n)
         fail("no Vulkan device");
      n = 16;
      vkGetPhysicalDeviceQueueFamilyProperties(gpu, &n, families);
      for (i = 0; i < n; i++)
         if ((families[i].queueFlags & 3) == 3)
            break;
      family = i;
      qi.sType            = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
      qi.queueFamilyIndex = family;
      qi.queueCount       = 1;
      qi.pQueuePriorities = &one;
      di.sType                = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
      di.queueCreateInfoCount = 1;
      di.pQueueCreateInfos    = &qi;
      if (vkCreateDevice(gpu, &di, NULL, &device) != VK_SUCCESS)
         fail("no device");
   }
   {
      VkCommandPoolCreateInfo pi;
      VkCommandBufferAllocateInfo ci;
      VkBufferCreateInfo bi;
      VkMemoryAllocateInfo mi;
      VkMemoryRequirements mr;
      VkPhysicalDeviceMemoryProperties mp;
      I(vkGetPhysicalDeviceMemoryProperties);
      D(vkGetDeviceQueue); D(vkCreateCommandPool); D(vkAllocateCommandBuffers); D(vkCreateBuffer);
      D(vkGetBufferMemoryRequirements); D(vkAllocateMemory); D(vkBindBufferMemory); D(vkMapMemory);

      vkGetDeviceQueue(device, family, 0, &queue);
      memset(&pi, 0, sizeof(pi));
      memset(&ci, 0, sizeof(ci));
      memset(&bi, 0, sizeof(bi));
      memset(&mi, 0, sizeof(mi));
      pi.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
      pi.flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
      pi.queueFamilyIndex = family;
      vkCreateCommandPool(device, &pi, NULL, &pool);
      ci.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
      ci.commandPool        = pool;
      ci.commandBufferCount = 1;
      vkAllocateCommandBuffers(device, &ci, &commands);
      bi.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
      bi.size  = MOST_W * MOST_H * 4;
      bi.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
      vkCreateBuffer(device, &bi, NULL, &back);
      vkGetBufferMemoryRequirements(device, back, &mr);
      vkGetPhysicalDeviceMemoryProperties(gpu, &mp);
      for (i = 0; i < mp.memoryTypeCount; i++)
         if ((mr.memoryTypeBits & (1u << i)) && (mp.memoryTypes[i].propertyFlags & 6) == 6)
            break;
      mi.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
      mi.allocationSize  = mr.size;
      mi.memoryTypeIndex = i;
      vkAllocateMemory(device, &mi, NULL, &back_memory);
      vkBindBufferMemory(device, back, back_memory, 0);
      vkMapMemory(device, back_memory, 0, VK_WHOLE_SIZE, 0, (void **) &back_mapped);
   }
   lent.interface_type          = RETRO_HW_RENDER_INTERFACE_VULKAN;
   lent.interface_version       = RETRO_HW_RENDER_INTERFACE_VULKAN_VERSION;
   lent.handle                  = &lent;
   lent.instance                = instance;
   lent.gpu                     = gpu;
   lent.device                  = device;
   lent.get_device_proc_addr    = gdpa;
   lent.get_instance_proc_addr  = gipa;
   lent.queue                   = queue;
   lent.queue_index             = family;
   lent.set_image               = set_image;
   lent.get_sync_index          = sync_index;
   lent.get_sync_index_mask     = sync_mask;
   lent.set_command_buffers     = set_commands;
   lent.wait_sync_index         = nothing;
   lent.lock_queue              = nothing;
   lent.unlock_queue            = nothing;
   lent.set_signal_semaphore    = set_signal;
}

/* The picture that the core has shown, waiting for it */
static void read_back(struct core *c)
{
   VkCommandBufferBeginInfo bi;
   VkImageMemoryBarrier ib;
   VkBufferImageCopy copy;
   VkSubmitInfo si;
   D(vkBeginCommandBuffer); D(vkEndCommandBuffer); D(vkCmdPipelineBarrier);
   D(vkCmdCopyImageToBuffer); D(vkQueueSubmit); D(vkQueueWaitIdle);

   memset(&bi, 0, sizeof(bi));
   memset(&ib, 0, sizeof(ib));
   memset(&copy, 0, sizeof(copy));
   memset(&si, 0, sizeof(si));
   bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
   vkBeginCommandBuffer(commands, &bi);
   ib.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
   ib.srcAccessMask       = VK_ACCESS_SHADER_READ_BIT;
   ib.dstAccessMask       = VK_ACCESS_TRANSFER_READ_BIT;
   ib.oldLayout           = shown.image_layout;
   ib.newLayout           = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
   ib.srcQueueFamilyIndex = ib.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
   ib.image               = shown.create_info.image;
   ib.subresourceRange    = shown.create_info.subresourceRange;
   vkCmdPipelineBarrier(commands, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &ib);
   copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
   copy.imageSubresource.layerCount = 1;
   copy.imageExtent.width  = c->w;
   copy.imageExtent.height = c->h;
   copy.imageExtent.depth  = 1;
   vkCmdCopyImageToBuffer(commands, ib.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, back, 1, &copy);
   ib.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
   ib.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
   ib.oldLayout     = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
   ib.newLayout     = shown.image_layout;
   vkCmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, NULL, 0, NULL, 1, &ib);
   vkEndCommandBuffer(commands);
   si.sType              = VK_STRUCTURE_TYPE_SUBMIT_INFO;
   si.commandBufferCount = 1;
   si.pCommandBuffers    = &commands;
   vkQueueSubmit(queue, 1, &si, VK_NULL_HANDLE);
   vkQueueWaitIdle(queue);
   memcpy(c->picture, back_mapped, (size_t) c->w * c->h * 4);
}

#else
/* Direct3D 12 */
static ID3D12Device              *device;
static ID3D12CommandQueue        *queue;
static ID3D12CommandAllocator    *allocator;
static ID3D12GraphicsCommandList *commands;
static ID3D12Fence               *fence;
static UINT64                     fence_value;
static ID3D12Resource            *back;
static uint8_t                   *back_mapped;
static ID3D12Resource            *shown;
static ID3D12InfoQueue           *messages;
static unsigned                   sync_at;
static struct retro_hw_render_interface_d3d12 lent;
static struct retro_hw_render_interface_d3d11 lent_11;

static const GUID iid_device    = { 0x189819f1, 0x1db6, 0x4b57, { 0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7 } };
static const GUID iid_queue     = { 0x0ec870a6, 0x5d7e, 0x4c22, { 0x8c, 0xfc, 0x5b, 0xaa, 0xe0, 0x76, 0x16, 0xed } };
static const GUID iid_allocator = { 0x6102dee4, 0xaf59, 0x4b09, { 0xb9, 0x99, 0xb4, 0x4d, 0x73, 0xf0, 0x9b, 0x24 } };
static const GUID iid_list      = { 0x5b160d0f, 0xac1b, 0x4185, { 0x8b, 0xa8, 0xb3, 0xae, 0x42, 0xa5, 0xa4, 0x55 } };
static const GUID iid_fence     = { 0x0a753dcf, 0xc4d8, 0x4b91, { 0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76 } };
static const GUID iid_resource  = { 0x696442be, 0xa72e, 0x4059, { 0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad } };
static const GUID iid_debug     = { 0x344488b7, 0x6846, 0x474b, { 0xb9, 0x89, 0xf0, 0x27, 0x44, 0x82, 0x45, 0xe0 } };
static const GUID iid_messages  = { 0x0742a90b, 0xc387, 0x483f, { 0xb9, 0x46, 0x30, 0xa7, 0xe4, 0xe6, 0x14, 0x58 } };

static void set_texture(void *handle, ID3D12Resource *texture, DXGI_FORMAT format) { shown = texture; }
static unsigned get_sync_index(void *handle)      { return sync_at; }
static unsigned get_sync_index_mask(void *handle) { return 7; }
static void     wait_sync_index(void *handle)     { }
static void     set_texture_fenced(void *handle, ID3D12Resource *texture, DXGI_FORMAT format, ID3D12Fence *f, UINT64 value)
{
   shown = texture;
   queue->lpVtbl->Wait(queue, f, value);
}

/* Direct3D 11.  The state that a core can find is as bad as it gets: everything of it
 * is set to something that would show. */
static ID3D11Device        *device_11;
static ID3D11DeviceContext *context_11;
static ID3D11Texture2D     *shown_11;
static int                  locked_11;

static const GUID iid_texture_11 = { 0x6f15aaf2, 0xd208, 0x4e89, { 0x9a, 0xb4, 0x48, 0x95, 0x35, 0xd3, 0x4f, 0x9c } };

static bool lock_context(void *handle)
{
   D3D11_RECT r;

   if (locked_11++)
      return false;
   r.left = r.top = r.right = r.bottom = 0;
   context_11->lpVtbl->ClearState(context_11);
   context_11->lpVtbl->RSSetScissorRects(context_11, 1, &r);
   context_11->lpVtbl->IASetPrimitiveTopology(context_11, D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
   return true;
}
static void unlock_context(void *handle)
{
   if (!locked_11--)
      fail("unlock_context without the lock");
}
static void set_texture_11(void *handle, ID3D11Texture2D *texture)
{
   if (!locked_11)
      fail("set_texture without the lock");
   shown_11 = texture;
}
static void wait_sync_index_11(void *handle)
{
   if (locked_11)
      fail("wait_sync_index with the lock");
}

static void context_start_11(void)
{
   const HMODULE         lib    = LoadLibraryA("d3d11.dll");
   PFN_D3D11_CREATE_DEVICE create = lib ? (PFN_D3D11_CREATE_DEVICE) (void *) GetProcAddress(lib, "D3D11CreateDevice") : NULL;
   const D3D_FEATURE_LEVEL wanted = getenv("RHI_LEVEL_10") ? D3D_FEATURE_LEVEL_10_0 : D3D_FEATURE_LEVEL_11_0;

   if (!create)
      fail("no d3d11.dll");
   if (FAILED(create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, getenv("RHI_VALIDATE") ? D3D11_CREATE_DEVICE_DEBUG : 0, &wanted, 1,
         D3D11_SDK_VERSION, &device_11, &lent_11.featureLevel, &context_11)))
      fail("no Direct3D 11 device");
   lent_11.interface_type      = RETRO_HW_RENDER_INTERFACE_D3D11;
   lent_11.interface_version   = RETRO_HW_RENDER_INTERFACE_D3D11_VERSION;
   lent_11.handle              = &lent_11;
   lent_11.device              = device_11;
   lent_11.context             = context_11;
   lent_11.lock_context        = lock_context;
   lent_11.unlock_context      = unlock_context;
   lent_11.set_texture         = set_texture_11;
   lent_11.get_sync_index      = get_sync_index;
   lent_11.get_sync_index_mask = get_sync_index_mask;
   lent_11.wait_sync_index     = wait_sync_index_11;
}

static void read_back_11(struct core *c)
{
   D3D11_TEXTURE2D_DESC desc;
   D3D11_MAPPED_SUBRESOURCE at;
   ID3D11Texture2D *copy = NULL;
   unsigned y;

   if (locked_11)
      fail("video_refresh with the lock");
   if (lent_11.interface_version < RETRO_HW_RENDER_INTERFACE_D3D11_VERSION_2)
   {
      ID3D11ShaderResourceView *view = NULL;
      ID3D11Resource *of = NULL;

      context_11->lpVtbl->PSGetShaderResources(context_11, 0, 1, &view);
      if (!view)
         fail("no view in slot 0");
      view->lpVtbl->GetResource(view, &of);
      of->lpVtbl->QueryInterface(of, &iid_texture_11, (void **) &shown_11);
      /* the core has it, too */
      shown_11->lpVtbl->Release(shown_11);
      of->lpVtbl->Release(of);
      view->lpVtbl->Release(view);
   }
   shown_11->lpVtbl->GetDesc(shown_11, &desc);
   if (desc.Width != c->w || desc.Height != c->h)
      fail("the texture is not of the picture's size");
   desc.Usage          = D3D11_USAGE_STAGING;
   desc.BindFlags      = 0;
   desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
   if (FAILED(device_11->lpVtbl->CreateTexture2D(device_11, &desc, NULL, &copy)))
      fail("no texture to read from");
   context_11->lpVtbl->CopyResource(context_11, (ID3D11Resource *) copy, (ID3D11Resource *) shown_11);
   if (FAILED(context_11->lpVtbl->Map(context_11, (ID3D11Resource *) copy, 0, D3D11_MAP_READ, 0, &at)))
      fail("cannot read the picture");
   for (y = 0; y < c->h; y++)
      memcpy(c->picture + (size_t) y * c->w, (const uint8_t *) at.pData + (size_t) y * at.RowPitch, c->w * 4);
   context_11->lpVtbl->Unmap(context_11, (ID3D11Resource *) copy, 0);
   copy->lpVtbl->Release(copy);
   sync_at = (sync_at + 1) % 3;
}

static void context_start(void)
{
   const HMODULE lib = LoadLibraryA("d3d12.dll");
   PFN_D3D12_CREATE_DEVICE create = lib ? (PFN_D3D12_CREATE_DEVICE) (void *) GetProcAddress(lib, "D3D12CreateDevice") : NULL;
   D3D12_COMMAND_QUEUE_DESC qd;
   D3D12_HEAP_PROPERTIES    heap;
   D3D12_RESOURCE_DESC      desc;

   if (eleven)
   {
      context_start_11();
      return;
   }
   if (!create)
      fail("no d3d12.dll");
   if (getenv("RHI_VALIDATE"))
   {
      PFN_D3D12_GET_DEBUG_INTERFACE get = (PFN_D3D12_GET_DEBUG_INTERFACE) (void *) GetProcAddress(lib, "D3D12GetDebugInterface");
      ID3D12Debug *debug = NULL;

      if (!get || FAILED(get(&iid_debug, (void **) &debug)))
         fail("no debug layer");
      debug->lpVtbl->EnableDebugLayer(debug);
   }
   memset(&qd, 0, sizeof(qd));
   memset(&heap, 0, sizeof(heap));
   memset(&desc, 0, sizeof(desc));
   qd.Type               = D3D12_COMMAND_LIST_TYPE_DIRECT;
   heap.Type             = D3D12_HEAP_TYPE_READBACK;
   desc.Dimension        = D3D12_RESOURCE_DIMENSION_BUFFER;
   desc.Width            = MOST_W * MOST_H * 4;
   desc.Height           = 1;
   desc.DepthOrArraySize = 1;
   desc.MipLevels        = 1;
   desc.SampleDesc.Count = 1;
   desc.Layout           = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
   if (FAILED(create(NULL, D3D_FEATURE_LEVEL_11_0, &iid_device, (void **) &device)))
      fail("no Direct3D 12 device");
   if (getenv("RHI_VALIDATE"))
      device->lpVtbl->QueryInterface(device, &iid_messages, (void **) &messages);
   if (FAILED(device->lpVtbl->CreateCommandQueue(device, &qd, &iid_queue, (void **) &queue))
         || FAILED(device->lpVtbl->CreateCommandAllocator(device, qd.Type, &iid_allocator, (void **) &allocator))
         || FAILED(device->lpVtbl->CreateCommandList(device, 0, qd.Type, allocator, NULL, &iid_list, (void **) &commands))
         || FAILED(commands->lpVtbl->Close(commands))
         || FAILED(device->lpVtbl->CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &iid_fence, (void **) &fence))
         || FAILED(device->lpVtbl->CreateCommittedResource(device, &heap, D3D12_HEAP_FLAG_NONE, &desc,
               D3D12_RESOURCE_STATE_COPY_DEST, NULL, &iid_resource, (void **) &back))
         || FAILED(back->lpVtbl->Map(back, 0, NULL, (void **) &back_mapped)))
      fail("cannot start");
   lent.interface_type      = RETRO_HW_RENDER_INTERFACE_D3D12;
   lent.interface_version   = RETRO_HW_RENDER_INTERFACE_D3D12_VERSION;
   lent.handle              = &lent;
   lent.device              = device;
   lent.queue               = queue;
   lent.required_state      = D3D12_RESOURCE_STATE_COPY_SOURCE;
   lent.set_texture         = set_texture;
   lent.get_sync_index      = get_sync_index;
   lent.get_sync_index_mask = get_sync_index_mask;
   lent.wait_sync_index     = wait_sync_index;
   lent.set_texture_fenced  = set_texture_fenced;
}

/* The picture that the core has shown, waiting for it */
static void read_back(struct core *c)
{
   const unsigned pitch = (c->w * 4 + 255) & ~255u;
   D3D12_TEXTURE_COPY_LOCATION from, to;
   D3D12_BOX box;
   ID3D12CommandList *list = (ID3D12CommandList *) commands;
   unsigned y;

   if (eleven)
   {
      read_back_11(c);
      return;
   }
   memset(&from, 0, sizeof(from));
   memset(&to, 0, sizeof(to));
   from.pResource = shown;
   from.Type      = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
   to.pResource   = back;
   to.Type        = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
   to.PlacedFootprint.Footprint.Format   = DXGI_FORMAT_R8G8B8A8_UNORM;
   to.PlacedFootprint.Footprint.Width    = c->w;
   to.PlacedFootprint.Footprint.Height   = c->h;
   to.PlacedFootprint.Footprint.Depth    = 1;
   to.PlacedFootprint.Footprint.RowPitch = pitch;
   box.left  = box.top = box.front = 0;
   box.right = c->w;
   box.bottom = c->h;
   box.back  = 1;
   allocator->lpVtbl->Reset(allocator);
   commands->lpVtbl->Reset(commands, allocator, NULL);
   commands->lpVtbl->CopyTextureRegion(commands, &to, 0, 0, 0, &from, &box);
   commands->lpVtbl->Close(commands);
   queue->lpVtbl->ExecuteCommandLists(queue, 1, &list);
   queue->lpVtbl->Signal(queue, fence, ++fence_value);
   fence->lpVtbl->SetEventOnCompletion(fence, fence_value, NULL);
   for (y = 0; y < c->h; y++)
      memcpy(c->picture + (size_t) y * c->w, back_mapped + (size_t) y * pitch, c->w * 4);
   sync_at = (sync_at + 1) % 3;
   if (messages)
   {
      const UINT64 n = messages->lpVtbl->GetNumStoredMessages(messages);
      UINT64 i;

      for (i = 0; i < n; i++)
      {
         SIZE_T size = 0;
         D3D12_MESSAGE *m;

         messages->lpVtbl->GetMessage(messages, i, NULL, &size);
         m = (D3D12_MESSAGE *) malloc(size);
         if (SUCCEEDED(messages->lpVtbl->GetMessage(messages, i, m, &size)) && m->Severity <= D3D12_MESSAGE_SEVERITY_WARNING
               && complaints++ < 10)
            fprintf(stderr, "validation: %s\n", m->pDescription);
         free(m);
      }
      messages->lpVtbl->ClearStoredMessages(messages);
   }
}
#endif

/* The frontend */
static bool environment(unsigned cmd, void *data)
{
   switch (cmd)
   {
      case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
         return true;
      case RETRO_ENVIRONMENT_GET_VARIABLE:
      {
         struct retro_variable *v = (struct retro_variable *) data;

         v->value = NULL;
         if (!strcmp(v->key, "snes9x_2010_renderer"))
            v->value = now->gpu ? RENDERER : "software";
         else if (!strcmp(v->key, "snes9x_2010_gpu_resolution"))
            v->value = scale_option;
         else if (!strcmp(v->key, "snes9x_2010_superfx_resolution") && getenv("RHI_SUPERFX"))
            v->value = scale_option;
         else if (!strcmp(v->key, "snes9x_2010_pseudo_hires_blend"))
            v->value = getenv("RHI_BLEND") ? "enabled" : "disabled";
         return v->value != NULL;
      }
      case RETRO_ENVIRONMENT_SET_HW_RENDER:
         now->hw = *(struct retro_hw_render_callback *) data;
         return now->hw.context_type == CONTEXT;
      case RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE:
#if defined(_WIN32)
         if (eleven)
         {
            *(const void **) data = &lent_11;
            return true;
         }
#endif
         *(const void **) data = &lent;
         return true;
#if defined(_WIN32)
      case RETRO_ENVIRONMENT_GET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_SUPPORT:
         ((struct retro_hw_render_context_negotiation_interface *) data)->interface_version = getenv("RHI_INTERFACE_1") ? 0 : 1;
         return true;
      case RETRO_ENVIRONMENT_SET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE:
         if (eleven)
            lent_11.interface_version = ((const struct retro_hw_render_context_negotiation_interface_d3d11 *) data)->max_render_interface_version;
         else
            lent.interface_version = ((const struct retro_hw_render_context_negotiation_interface_d3d12 *) data)->max_render_interface_version;
         return true;
#endif
      case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:
         *(bool *) data = switch_each && frame_at && frame_at % switch_each == 0;
         return true;
      default:
         return false;
   }
}

static void video(const void *data, unsigned w, unsigned h, size_t pitch)
{
   unsigned x, y;

   if (!data)
      return;
   now->w     = w;
   now->h     = h;
   now->fresh = 1;
   if (data == RETRO_HW_FRAME_BUFFER_VALID)
   {
      read_back(now);
      return;
   }
   for (y = 0; y < h; y++)
   {
      const uint16_t *row = (const uint16_t *) ((const char *) data + y * pitch);

      for (x = 0; x < w; x++)
      {
         const uint32_t c = row[x], r = c >> 11, g = (c >> 5) & 63, b = c & 31;

         now->picture[y * w + x] = ((r << 3) | (r >> 2)) | (((g << 2) | (g >> 4)) << 8) | (((b << 3) | (b >> 2)) << 16);
      }
   }
}

static void   audio_one(int16_t l, int16_t r) { }
static size_t audio(const int16_t *data, size_t frames) { return frames; }
static void   poll_input(void) { }
static int16_t input(unsigned port, unsigned dev, unsigned index, unsigned id)
{
   if (port || (frame_at / 37) % 3)
      return 0;
   return id == RETRO_DEVICE_ID_JOYPAD_START || id == RETRO_DEVICE_ID_JOYPAD_A || id == RETRO_DEVICE_ID_JOYPAD_B
      || (id == RETRO_DEVICE_ID_JOYPAD_RIGHT && ((frame_at / 300) & 1));
}

static void *symbol(struct core *c, const char *name)
{
   void *p = dlsym(c->lib, name);

   if (!p)
      fail(name);
   return p;
}

static void start(struct core *c, const char *path, const char *rom, const void *data, size_t size)
{
   struct retro_game_info info;

   now     = c;
   c->lib  = dlopen(path, RTLD_NOW | RTLD_LOCAL);
   if (!c->lib)
      fail(dlerror());
   c->picture = (uint32_t *) calloc(MOST_W * MOST_H, 4);
   *(void **) &c->run    = symbol(c, "retro_run");
   *(void **) &c->unload = symbol(c, "retro_unload_game");
   *(void **) &c->deinit = symbol(c, "retro_deinit");
   ((void (*)(retro_environment_t)) symbol(c, "retro_set_environment"))(environment);
   ((void (*)(retro_video_refresh_t)) symbol(c, "retro_set_video_refresh"))(video);
   ((void (*)(retro_audio_sample_t)) symbol(c, "retro_set_audio_sample"))(audio_one);
   ((void (*)(retro_audio_sample_batch_t)) symbol(c, "retro_set_audio_sample_batch"))(audio);
   ((void (*)(retro_input_poll_t)) symbol(c, "retro_set_input_poll"))(poll_input);
   ((void (*)(retro_input_state_t)) symbol(c, "retro_set_input_state"))(input);
   ((void (*)(void)) symbol(c, "retro_init"))();
   memset(&info, 0, sizeof(info));
   info.path = rom;
   info.data = data;
   info.size = size;
   if (!((bool (*)(const struct retro_game_info *)) symbol(c, "retro_load_game"))(&info))
      fail("the core does not take the ROM");
   if (c->gpu)
   {
      if (!c->hw.context_reset)
         fail("the core has not asked for a context");
      c->hw.context_reset();
   }
}

int main(int argc, char **argv)
{
   unsigned frames = (argc > 3) ? (unsigned) atoi(argv[3]) : 600, from = (argc > 4) ? (unsigned) atoi(argv[4]) : 0;
   unsigned different = 0, compared = 0, i;
   char     copy[4096];
   const int scaled = argc > 5 && strcmp(argv[5], "1x") && !getenv("RHI_SUPERFX");
   FILE    *f;
   void    *rom;
   long     size;

   if (argc < 3)
      return 2;
   if (argc > 5)
      scale_option = argv[5];
   f = fopen(argv[2], "rb");
   if (!f)
      fail("no ROM");
   fseek(f, 0, SEEK_END);
   size = ftell(f);
   rewind(f);
   rom = malloc((size_t) size);
   if (fread(rom, 1, (size_t) size, f) != (size_t) size)
      fail("cannot read the ROM");
   fclose(f);

   /* one that is opened twice is one and the same */
#if defined(_WIN32)
   snprintf(copy, sizeof(copy), "%s.2.dll", argv[1]);
   if (!CopyFileA(argv[1], copy, FALSE))
      fail("cannot copy the core");
#else
   strcpy(copy, "/tmp/rhi_test_XXXXXX");
   {
      const int fd = mkstemp(copy);
      char      command[8192];

      close(fd);
      snprintf(command, sizeof(command), "cp '%s' %s", argv[1], copy);
      if (system(command))
         fail("cannot copy the core");
   }
#endif
#if defined(_WIN32)
   eleven = getenv("RHI_D3D11") != NULL;
#endif
   context_start();
   cores[1].gpu = 1;
   start(&cores[0], argv[1], argv[2], rom, (size_t) size);
   start(&cores[1], copy, argv[2], rom, (size_t) size);
#if !defined(_WIN32)
   unlink(copy);
#endif

   if (scaled && getenv("RHI_SWITCH"))
      switch_each = (unsigned) atoi(getenv("RHI_SWITCH"));
   for (frame_at = 0; frame_at < frames; frame_at++)
   {
      static const char *const scales[] = { "4x", "1x", "8x", "2x" };

      if (switch_each)
         scale_option = scales[(frame_at / switch_each) & 3];
      const struct core *a = &cores[0], *b = &cores[1];
      unsigned x, y, bad = 0, bx = 0, by = 0;

      for (i = 0; i < 2; i++)
      {
         now        = &cores[i];
         now->fresh = 0;
         now->run();
      }
      if (frame_at < from || scaled)
         continue;
      if (a->fresh != b->fresh)
      {
         printf("frame %u: only one of them has a picture\n", frame_at);
         different++;
         continue;
      }
      if (!a->fresh)
         continue;
      compared++;
      for (y = 0; y < b->h; y++)
         for (x = 0; x < b->w; x++)
            if ((a->picture[y * a->h / b->h * a->w + x * a->w / b->w] ^ b->picture[y * b->w + x]) & 0xffffff)
               if (!bad++)
               {
                  bx = x;
                  by = y;
               }
      if (bad && different++ < 8)
         printf("frame %u: %u pixels of %ux%u (%ux%u), from %u,%u: %06x is %06x\n", frame_at, bad, b->w, b->h, a->w, a->h,
               bx, by, a->picture[by * a->h / b->h * a->w + bx * a->w / b->w] & 0xffffff, b->picture[by * b->w + bx] & 0xffffff);
   }
   {
      void  *state[2];
      size_t n = 0;

      for (i = 0; i < 2; i++)
      {
         now      = &cores[i];
         n        = ((size_t (*)(void)) symbol(now, "retro_serialize_size"))();
         state[i] = calloc(n, 1);
         ((bool (*)(void *, size_t)) symbol(now, "retro_serialize"))(state[i], n);
      }
      if (memcmp(state[0], state[1], n))
      {
         printf("the state is another\n");
         different++;
      }
   }
   if (argc > 6)
      for (i = 0; i < 2; i++)
      {
         char name[4096];
         unsigned k;

         snprintf(name, sizeof(name), "%s%s", argv[6], i ? "" : ".software.ppm");
         f = fopen(name, "wb");
         fprintf(f, "P6\n%u %u\n255\n", cores[i].w, cores[i].h);
         for (k = 0; k < cores[i].w * cores[i].h; k++)
            fwrite(&cores[i].picture[k], 1, 3, f);
         fclose(f);
      }
   now = &cores[1];
   cores[1].hw.context_destroy();
   cores[1].unload();
   cores[1].deinit();
   now = &cores[0];
   cores[0].unload();
   cores[0].deinit();
   printf("%u pictures, %u different, %d complaints\n", compared, different, complaints);
   return different || complaints;
}
