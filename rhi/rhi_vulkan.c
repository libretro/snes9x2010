/* rhi_vulkan.c - the Vulkan device of rhi.h.
 *
 * Vulkan 1.0, and nothing but that.  Every frame goes to the next of a ring of
 * slots, each with memory, commands, a picture and a fence of its own.  One that the
 * GPU has not done with is never waited for: that frame is left out.  The frontend's
 * sync index is not looked at, as it is another thread's where the video has one.
 *
 * The shader is SPIR-V from rhi/shaders/generated, and its pipeline is made with the
 * context.  Nothing links to libvulkan: all of it comes from the frontend. */

#include <string.h>

#include <libretro.h>

#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <libretro_vulkan.h>

#include "rhi.h"
#include "shaders/generated/spv/ppu_comp.h"

static retro_environment_t	environ_cb;

#define SLOTS	5

#define VK_ALL(X) \
	X(CreateBuffer) X(DestroyBuffer) X(GetBufferMemoryRequirements) X(BindBufferMemory) \
	X(CreateImage) X(DestroyImage) X(GetImageMemoryRequirements) X(BindImageMemory) \
	X(CreateImageView) X(DestroyImageView) X(AllocateMemory) X(FreeMemory) X(MapMemory) \
	X(CreateDescriptorSetLayout) X(DestroyDescriptorSetLayout) X(CreateDescriptorPool) \
	X(DestroyDescriptorPool) X(AllocateDescriptorSets) X(UpdateDescriptorSets) \
	X(CreatePipelineLayout) X(DestroyPipelineLayout) X(CreateShaderModule) X(DestroyShaderModule) \
	X(CreateComputePipelines) X(DestroyPipeline) X(CreateCommandPool) X(DestroyCommandPool) \
	X(AllocateCommandBuffers) X(BeginCommandBuffer) X(EndCommandBuffer) X(ResetCommandPool) \
	X(CreateFence) X(DestroyFence) X(ResetFences) X(GetFenceStatus) X(QueueSubmit) X(DeviceWaitIdle) \
	X(CmdCopyBuffer) X(CmdPipelineBarrier) X(CmdBindPipeline) X(CmdBindDescriptorSets) \
	X(CmdPushConstants) X(CmdDispatch)

#define VK_MEMBER(NAME)	PFN_vk##NAME	NAME;
static struct
{
	VK_ALL(VK_MEMBER)
} vk;

struct slot
{
	/* written here, and read by the shader from its own memory */
	VkBuffer	upload, data;
	VkDeviceMemory	upload_memory, data_memory;
	uint32_t	*mapped;
	VkImage	image;
	VkDeviceMemory	image_memory;
	unsigned	width, height;
	VkCommandPool	pool;
	VkCommandBuffer	commands;
	VkDescriptorSet	set;
	VkFence	fence;
	int	pending;	/* the fence is still to be looked at */
	struct retro_vulkan_image	shown;
};

static struct retro_hw_render_callback	hw;
static const struct retro_hw_render_interface_vulkan	*frontend;	/* NULL without a context */
static VkDevice	device;
static VkPhysicalDeviceMemoryProperties	memory;
static VkDescriptorSetLayout	set_layout;
static VkPipelineLayout	layout;
static VkPipeline	pipeline;
static VkDescriptorPool	descriptors;
static struct slot	slots[SLOTS];
static unsigned	next_slot;

static void buffer_free (VkBuffer *buffer, VkDeviceMemory *at)
{
	vk.DestroyBuffer(device, *buffer, NULL);
	vk.FreeMemory(device, *at, NULL);
	*buffer = VK_NULL_HANDLE;
	*at     = VK_NULL_HANDLE;
}

static void image_free (struct slot *s)
{
	vk.DestroyImageView(device, s->shown.image_view, NULL);
	vk.DestroyImage(device, s->image, NULL);
	vk.FreeMemory(device, s->image_memory, NULL);
	s->shown.image_view = VK_NULL_HANDLE;
	s->image            = VK_NULL_HANDLE;
	s->image_memory     = VK_NULL_HANDLE;
	s->width            = 0;
	s->height           = 0;
}

/* Memory of one of the types allowed, with all that is needed, or else with any */
static int memory_for (VkDeviceMemory *out, const VkMemoryRequirements *of, VkMemoryPropertyFlags needed, int or_any)
{
	VkMemoryAllocateInfo	info;
	uint32_t	i;

	for (i = 0; i < memory.memoryTypeCount; i++)
		if ((of->memoryTypeBits & (1u << i)) && (memory.memoryTypes[i].propertyFlags & needed) == needed)
			break;
	if (i == memory.memoryTypeCount)
	{
		if (!or_any)
			return FALSE;
		for (i = 0; !(of->memoryTypeBits & (1u << i)); i++)
			;
	}
	info.sType           = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	info.pNext           = NULL;
	info.allocationSize  = of->size;
	info.memoryTypeIndex = i;
	return vk.AllocateMemory(device, &info, NULL, out) == VK_SUCCESS;
}

static int buffer_make (VkBuffer *buffer, VkDeviceMemory *at, VkBufferUsageFlags usage, VkMemoryPropertyFlags needed, int or_any)
{
	VkBufferCreateInfo	info;
	VkMemoryRequirements	of;

	info.sType                 = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	info.pNext                 = NULL;
	info.flags                 = 0;
	info.size                  = RHI_FRAME_WORDS * sizeof(uint32_t);
	info.usage                 = usage;
	info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
	info.queueFamilyIndexCount = 0;
	info.pQueueFamilyIndices   = NULL;
	if (vk.CreateBuffer(device, &info, NULL, buffer) != VK_SUCCESS)
		return FALSE;
	vk.GetBufferMemoryRequirements(device, *buffer, &of);
	return memory_for(at, &of, needed, or_any) && vk.BindBufferMemory(device, *buffer, *at, 0) == VK_SUCCESS;
}

static int image_make (struct slot *s, unsigned width, unsigned height)
{
	VkImageCreateInfo	info;
	VkImageViewCreateInfo	*view = &s->shown.create_info;
	VkMemoryRequirements	of;
	VkDescriptorImageInfo	image;
	VkWriteDescriptorSet	write;

	info.sType                 = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	info.pNext                 = NULL;
	info.flags                 = 0;
	info.imageType             = VK_IMAGE_TYPE_2D;
	info.format                = VK_FORMAT_R8G8B8A8_UNORM;
	info.extent.width          = width;
	info.extent.height         = height;
	info.extent.depth          = 1;
	info.mipLevels             = 1;
	info.arrayLayers           = 1;
	info.samples               = VK_SAMPLE_COUNT_1_BIT;
	info.tiling                = VK_IMAGE_TILING_OPTIMAL;
	/* the frontend copies it for screenshots and when it pauses */
	info.usage                 = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
	info.sharingMode           = VK_SHARING_MODE_EXCLUSIVE;
	info.queueFamilyIndexCount = 0;
	info.pQueueFamilyIndices   = NULL;
	info.initialLayout         = VK_IMAGE_LAYOUT_UNDEFINED;
	if (vk.CreateImage(device, &info, NULL, &s->image) != VK_SUCCESS)
		return FALSE;
	vk.GetImageMemoryRequirements(device, s->image, &of);
	if (!memory_for(&s->image_memory, &of, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, TRUE)
			|| vk.BindImageMemory(device, s->image, s->image_memory, 0) != VK_SUCCESS)
		return FALSE;

	view->sType                           = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	view->pNext                           = NULL;
	view->flags                           = 0;
	view->image                           = s->image;
	view->viewType                        = VK_IMAGE_VIEW_TYPE_2D;
	view->format                          = VK_FORMAT_R8G8B8A8_UNORM;
	view->components.r                    = VK_COMPONENT_SWIZZLE_IDENTITY;
	view->components.g                    = VK_COMPONENT_SWIZZLE_IDENTITY;
	view->components.b                    = VK_COMPONENT_SWIZZLE_IDENTITY;
	view->components.a                    = VK_COMPONENT_SWIZZLE_IDENTITY;
	view->subresourceRange.aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT;
	view->subresourceRange.baseMipLevel   = 0;
	view->subresourceRange.levelCount     = 1;
	view->subresourceRange.baseArrayLayer = 0;
	view->subresourceRange.layerCount     = 1;
	if (vk.CreateImageView(device, view, NULL, &s->shown.image_view) != VK_SUCCESS)
		return FALSE;
	s->shown.image_layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	s->width              = width;
	s->height             = height;

	image.sampler          = VK_NULL_HANDLE;
	image.imageView        = s->shown.image_view;
	image.imageLayout      = VK_IMAGE_LAYOUT_GENERAL;
	write.sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	write.pNext            = NULL;
	write.dstSet           = s->set;
	write.dstBinding       = 1;
	write.dstArrayElement  = 0;
	write.descriptorCount  = 1;
	write.descriptorType   = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
	write.pImageInfo       = &image;
	write.pBufferInfo      = NULL;
	write.pTexelBufferView = NULL;
	vk.UpdateDescriptorSets(device, 1, &write, 0, NULL);
	return TRUE;
}

static int pipeline_make (void)
{
	VkDescriptorSetLayoutBinding	bindings[2];
	VkDescriptorSetLayoutCreateInfo	sets;
	VkPushConstantRange	push;
	VkPipelineLayoutCreateInfo	whole;
	VkShaderModuleCreateInfo	code;
	VkComputePipelineCreateInfo	info;
	VkDescriptorPoolSize	sizes[2];
	VkDescriptorPoolCreateInfo	pool;
	VkShaderModule	module;
	VkResult	made;
	int	i;

	for (i = 0; i < 2; i++)
	{
		bindings[i].binding            = (uint32_t) i;
		bindings[i].descriptorType     = i ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
		bindings[i].descriptorCount    = 1;
		bindings[i].stageFlags         = VK_SHADER_STAGE_COMPUTE_BIT;
		bindings[i].pImmutableSamplers = NULL;
		sizes[i].type                  = bindings[i].descriptorType;
		sizes[i].descriptorCount       = SLOTS;
	}
	sets.sType        = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	sets.pNext        = NULL;
	sets.flags        = 0;
	sets.bindingCount = 2;
	sets.pBindings    = bindings;
	if (vk.CreateDescriptorSetLayout(device, &sets, NULL, &set_layout) != VK_SUCCESS)
		return FALSE;

	push.stageFlags              = VK_SHADER_STAGE_COMPUTE_BIT;
	push.offset                  = 0;
	push.size                    = 4 * sizeof(uint32_t);
	whole.sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	whole.pNext                  = NULL;
	whole.flags                  = 0;
	whole.setLayoutCount         = 1;
	whole.pSetLayouts            = &set_layout;
	whole.pushConstantRangeCount = 1;
	whole.pPushConstantRanges    = &push;
	if (vk.CreatePipelineLayout(device, &whole, NULL, &layout) != VK_SUCCESS)
		return FALSE;

	pool.sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	pool.pNext         = NULL;
	pool.flags         = 0;
	pool.maxSets       = SLOTS;
	pool.poolSizeCount = 2;
	pool.pPoolSizes    = sizes;
	if (vk.CreateDescriptorPool(device, &pool, NULL, &descriptors) != VK_SUCCESS)
		return FALSE;

	code.sType    = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	code.pNext    = NULL;
	code.flags    = 0;
	code.codeSize = sizeof(spv_ppu_comp);
	code.pCode    = spv_ppu_comp;
	if (vk.CreateShaderModule(device, &code, NULL, &module) != VK_SUCCESS)
		return FALSE;
	info.sType                     = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
	info.pNext                     = NULL;
	info.flags                     = 0;
	info.stage.sType               = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	info.stage.pNext               = NULL;
	info.stage.flags               = 0;
	info.stage.stage               = VK_SHADER_STAGE_COMPUTE_BIT;
	info.stage.module              = module;
	info.stage.pName               = "main";
	info.stage.pSpecializationInfo = NULL;
	info.layout                    = layout;
	info.basePipelineHandle        = VK_NULL_HANDLE;
	info.basePipelineIndex         = -1;
	made = vk.CreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, NULL, &pipeline);
	vk.DestroyShaderModule(device, module, NULL);
	return made == VK_SUCCESS;
}

static int slot_make (struct slot *s)
{
	VkCommandPoolCreateInfo	pool;
	VkCommandBufferAllocateInfo	commands;
	VkDescriptorSetAllocateInfo	set;
	VkFenceCreateInfo	fence;
	VkDescriptorBufferInfo	buffer;
	VkWriteDescriptorSet	write;

	if (!buffer_make(&s->upload, &s->upload_memory, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
				VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, FALSE)
			|| !buffer_make(&s->data, &s->data_memory, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
				VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, TRUE)
			|| vk.MapMemory(device, s->upload_memory, 0, VK_WHOLE_SIZE, 0, (void **) &s->mapped) != VK_SUCCESS)
		return FALSE;

	pool.sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	pool.pNext            = NULL;
	pool.flags            = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
	pool.queueFamilyIndex = frontend->queue_index;
	if (vk.CreateCommandPool(device, &pool, NULL, &s->pool) != VK_SUCCESS)
		return FALSE;
	commands.sType              = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	commands.pNext              = NULL;
	commands.commandPool        = s->pool;
	commands.level              = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	commands.commandBufferCount = 1;
	fence.sType                 = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fence.pNext                 = NULL;
	fence.flags                 = 0;
	set.sType                   = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	set.pNext                   = NULL;
	set.descriptorPool          = descriptors;
	set.descriptorSetCount      = 1;
	set.pSetLayouts             = &set_layout;
	if (vk.AllocateCommandBuffers(device, &commands, &s->commands) != VK_SUCCESS
			|| vk.CreateFence(device, &fence, NULL, &s->fence) != VK_SUCCESS
			|| vk.AllocateDescriptorSets(device, &set, &s->set) != VK_SUCCESS)
		return FALSE;

	buffer.buffer          = s->data;
	buffer.offset          = 0;
	buffer.range           = VK_WHOLE_SIZE;
	write.sType            = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	write.pNext            = NULL;
	write.dstSet           = s->set;
	write.dstBinding       = 0;
	write.dstArrayElement  = 0;
	write.descriptorCount  = 1;
	write.descriptorType   = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	write.pImageInfo       = NULL;
	write.pBufferInfo      = &buffer;
	write.pTexelBufferView = NULL;
	vk.UpdateDescriptorSets(device, 1, &write, 0, NULL);
	return TRUE;
}

static void context_destroy (void)
{
	int	i;

	S9xRhiFrameLost();
	if (!frontend)
		return;
	if (frontend->lock_queue)
		frontend->lock_queue(frontend->handle);
	vk.DeviceWaitIdle(device);
	if (frontend->unlock_queue)
		frontend->unlock_queue(frontend->handle);
	for (i = 0; i < SLOTS; i++)
	{
		struct slot	*s = &slots[i];

		buffer_free(&s->upload, &s->upload_memory);
		buffer_free(&s->data, &s->data_memory);
		image_free(s);
		vk.DestroyCommandPool(device, s->pool, NULL);
		vk.DestroyFence(device, s->fence, NULL);
	}
	memset(slots, 0, sizeof(slots));
	vk.DestroyPipeline(device, pipeline, NULL);
	vk.DestroyPipelineLayout(device, layout, NULL);
	vk.DestroyDescriptorPool(device, descriptors, NULL);
	vk.DestroyDescriptorSetLayout(device, set_layout, NULL);
	pipeline    = VK_NULL_HANDLE;
	layout      = VK_NULL_HANDLE;
	descriptors = VK_NULL_HANDLE;
	set_layout  = VK_NULL_HANDLE;
	frontend    = NULL;
}

static void context_reset (void)
{
	const struct retro_hw_render_interface	*found = NULL;
	PFN_vkGetPhysicalDeviceMemoryProperties	get_memory;
	int	i, all = TRUE;

	/* there can be one without the other before it having been taken down */
	context_destroy();
	if (!environ_cb(RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE, (void *) &found) || !found
			|| found->interface_type != RETRO_HW_RENDER_INTERFACE_VULKAN
			|| found->interface_version != RETRO_HW_RENDER_INTERFACE_VULKAN_VERSION)
		return;
	frontend = (const struct retro_hw_render_interface_vulkan *) found;
	device   = frontend->device;
#define VK_LOAD(NAME) \
	vk.NAME = (PFN_vk##NAME) frontend->get_device_proc_addr(device, "vk" #NAME); \
	all     = all && vk.NAME;
	VK_ALL(VK_LOAD)
#undef VK_LOAD
	get_memory = (PFN_vkGetPhysicalDeviceMemoryProperties) frontend->get_instance_proc_addr(frontend->instance, "vkGetPhysicalDeviceMemoryProperties");
	if (!all || !get_memory)
	{
		frontend = NULL;
		return;
	}
	get_memory(frontend->gpu, &memory);
	all = pipeline_make();
	for (i = 0; all && i < SLOTS; i++)
		all = slot_make(&slots[i]);
	next_slot = 0;
	if (!all)
		context_destroy();
}

static int vulkan_init (retro_environment_t environ_from)
{
	environ_cb = environ_from;
	memset(&hw, 0, sizeof(hw));
	hw.context_type    = RETRO_HW_CONTEXT_VULKAN;
	hw.version_major   = VK_MAKE_VERSION(1, 0, 18);
	hw.context_reset   = context_reset;
	hw.context_destroy = context_destroy;
	hw.cache_context   = false;
	return environ_cb(RETRO_ENVIRONMENT_SET_HW_RENDER, &hw);
}

static void vulkan_deinit (void)
{
	/* the frontend takes the context down, before or after this */
}

static uint32_t *vulkan_frame_begin (void)
{
	struct slot	*s = &slots[next_slot];

	if (!frontend)
		return NULL;
	if (s->pending && vk.GetFenceStatus(device, s->fence) != VK_SUCCESS)
		return NULL;
	s->pending = FALSE;
	return s->mapped;
}

static void image_barrier (const struct slot *s, VkAccessFlags from, VkAccessFlags to, VkImageLayout was, VkImageLayout is,
	VkPipelineStageFlags before, VkPipelineStageFlags after)
{
	VkImageMemoryBarrier	b;

	b.sType               = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	b.pNext               = NULL;
	b.srcAccessMask       = from;
	b.dstAccessMask       = to;
	b.oldLayout           = was;
	b.newLayout           = is;
	b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	b.image               = s->image;
	b.subresourceRange    = s->shown.create_info.subresourceRange;
	vk.CmdPipelineBarrier(s->commands, before, after, 0, 0, NULL, 0, NULL, 1, &b);
}

static int vulkan_frame_end (const struct rhi_picture *picture)
{
	struct slot	*s = &slots[next_slot];
	VkCommandBufferBeginInfo	begin;
	VkBufferMemoryBarrier	there;
	VkBufferCopy	copy;
	VkSubmitInfo	submit;
	VkResult	done;
	uint32_t	size[4];

	if (!frontend)
		return FALSE;
	if (s->width != picture->width || s->height != picture->height)
	{
		/* It was shown as many frames ago as there are slots. */
		image_free(s);
		if (!image_make(s, picture->width, picture->height))
		{
			image_free(s);
			return FALSE;
		}
	}
	begin.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	begin.pNext            = NULL;
	begin.flags            = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	begin.pInheritanceInfo = NULL;
	if (vk.ResetCommandPool(device, s->pool, 0) != VK_SUCCESS || vk.BeginCommandBuffer(s->commands, &begin) != VK_SUCCESS)
		return FALSE;

	copy.srcOffset            = 0;
	copy.dstOffset            = 0;
	copy.size                 = picture->words * sizeof(uint32_t);
	there.sType               = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
	there.pNext               = NULL;
	there.srcAccessMask       = VK_ACCESS_TRANSFER_WRITE_BIT;
	there.dstAccessMask       = VK_ACCESS_SHADER_READ_BIT;
	there.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	there.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	there.buffer              = s->data;
	there.offset              = 0;
	there.size                = VK_WHOLE_SIZE;
	vk.CmdCopyBuffer(s->commands, s->upload, s->data, 1, &copy);
	vk.CmdPipelineBarrier(s->commands, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT, 0, 0, NULL, 1, &there, 0, NULL);
	/* whoever looked at it last, in the frontend's commands */
	image_barrier(s, 0, VK_ACCESS_SHADER_WRITE_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL,
		VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT);

	size[0] = picture->width;
	size[1] = picture->height;
	size[2] = picture->scale | (picture->fields << 8) | (picture->blend ? 0x10000 : 0);
	size[3] = picture->fine;
	vk.CmdBindPipeline(s->commands, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);
	vk.CmdBindDescriptorSets(s->commands, VK_PIPELINE_BIND_POINT_COMPUTE, layout, 0, 1, &s->set, 0, NULL);
	vk.CmdPushConstants(s->commands, layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(size), size);
	vk.CmdDispatch(s->commands, (picture->width + 7) / 8, (picture->height + 7) / 8, 1);
	image_barrier(s, VK_ACCESS_SHADER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT, VK_IMAGE_LAYOUT_GENERAL,
		VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
		VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT);
	if (vk.EndCommandBuffer(s->commands) != VK_SUCCESS || vk.ResetFences(device, 1, &s->fence) != VK_SUCCESS)
		return FALSE;

	submit.sType                = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submit.pNext                = NULL;
	submit.waitSemaphoreCount   = 0;
	submit.pWaitSemaphores      = NULL;
	submit.pWaitDstStageMask    = NULL;
	submit.commandBufferCount   = 1;
	submit.pCommandBuffers      = &s->commands;
	submit.signalSemaphoreCount = 0;
	submit.pSignalSemaphores    = NULL;
	if (frontend->lock_queue)
		frontend->lock_queue(frontend->handle);
	done = vk.QueueSubmit(frontend->queue, 1, &submit, s->fence);
	if (frontend->unlock_queue)
		frontend->unlock_queue(frontend->handle);
	if (done != VK_SUCCESS)
		return FALSE;
	s->pending = TRUE;
	frontend->set_image(frontend->handle, &s->shown, 0, NULL, VK_QUEUE_FAMILY_IGNORED);
	next_slot = (next_slot + 1) % SLOTS;
	return TRUE;
}

const struct rhi_device	rhi_vulkan =
{
	"vulkan",
	vulkan_init,
	vulkan_deinit,
	vulkan_frame_begin,
	vulkan_frame_end
};
