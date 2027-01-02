/* rhi_test.c - the picture of the GPU against that of the software renderer.
 *
 * Runs a ROM on two copies of the core, one drawing in software and one on a
 * Vulkan device, and compares every picture, pixel by pixel.  At 1x the two have to
 * be the same.  It is a frontend with a Vulkan context and no window, so that Mesa's
 * llvmpipe will do; libvulkan is opened when it runs.
 *
 *   cc -O2 -o rhi_test tools/rhi_test.c -Irhi/include \
 *      -Ilibretro/libretro-common/include -ldl
 *   ./rhi_test snes9x2010_libretro.so game.sfc [frames [from [scale [out.ppm]]]]
 *
 * From frame from on they are compared.  With a scale there is nothing to compare,
 * and the last picture is written to out.ppm.  RHI_VALIDATE=1 has the validation
 * layers look on, and RHI_BLEND=1 is the option for blending pseudo-hires.  The state has to be the same in the end, too.  Prints the first
 * differences and exits non-zero on any; a core built with -DS9X_RHI_STATS says how
 * many of the lines were the GPU's. */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <dlfcn.h>
#include <unistd.h>

#include <libretro.h>
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <libretro_vulkan.h>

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
static int              complaints;
static struct retro_vulkan_image shown;
static struct retro_hw_render_interface_vulkan lent;

#define I(name) PFN_##name name = (PFN_##name) gipa(instance, #name)
#define D(name) PFN_##name name = (PFN_##name) gdpa(device, #name)

static void fail(const char *why)
{
   fprintf(stderr, "%s\n", why);
   exit(2);
}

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

static void vulkan_start(void)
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
            v->value = now->gpu ? "vulkan" : "software";
         else if (!strcmp(v->key, "snes9x_2010_gpu_resolution"))
            v->value = scale_option;
         else if (!strcmp(v->key, "snes9x_2010_pseudo_hires_blend"))
            v->value = getenv("RHI_BLEND") ? "enabled" : "disabled";
         return v->value != NULL;
      }
      case RETRO_ENVIRONMENT_SET_HW_RENDER:
         now->hw = *(struct retro_hw_render_callback *) data;
         return now->hw.context_type == RETRO_HW_CONTEXT_VULKAN;
      case RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE:
         *(const struct retro_hw_render_interface_vulkan **) data = &lent;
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
   char     copy[] = "/tmp/rhi_test_XXXXXX", command[4096];
   const int scaled = argc > 5 && strcmp(argv[5], "1x");
   FILE    *f;
   void    *rom;
   long     size;
   int      fd;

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
   fd = mkstemp(copy);
   close(fd);
   snprintf(command, sizeof(command), "cp '%s' %s", argv[1], copy);
   if (system(command))
      fail("cannot copy the core");
   vulkan_start();
   cores[1].gpu = 1;
   start(&cores[0], argv[1], argv[2], rom, (size_t) size);
   start(&cores[1], copy, argv[2], rom, (size_t) size);
   unlink(copy);

   for (frame_at = 0; frame_at < frames; frame_at++)
   {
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
