/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 22:29:19 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:41:13 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int	find_memory_type(t_renderer *renderer, u_int32_t type_filter, VkMemoryPropertyFlags properties)
{
	VkPhysicalDeviceMemoryProperties	mem_properties;
	vkGetPhysicalDeviceMemoryProperties(renderer->physical_device, &mem_properties);
	for (int i = 0; i < mem_properties.memoryTypeCount; i++)
		if ((type_filter & (1 << i)) && (mem_properties.memoryTypes[i].propertyFlags & properties) == properties)
			return (i);
	return (-1);
}

bool	create_image(t_renderer *renderer, u_int32_t width, u_int32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage *image, VkDeviceMemory *image_memory, int array_layers)
{
	VkImageCreateInfo	image_info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
		.imageType = VK_IMAGE_TYPE_2D,
		.extent.width = width,
		.extent.height = height,
		.extent.depth = 1,
		.mipLevels = 1,
		.arrayLayers = array_layers,
		.format = format,
		.tiling = tiling,
		.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
		.usage = usage,
		.sharingMode = VK_SHARING_MODE_EXCLUSIVE,
		.samples = VK_SAMPLE_COUNT_1_BIT,
		.flags = 0,
	};
	VkResult			result;
	result = vkCreateImage(renderer->device, &image_info, NULL, image);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	VkMemoryRequirements	mem_requirements;
	vkGetImageMemoryRequirements(renderer->device, *image, &mem_requirements);
	VkMemoryAllocateInfo	alloc_info = {
		.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
		.allocationSize = mem_requirements.size,
		.memoryTypeIndex = find_memory_type(renderer, mem_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT),
	};
	result = vkAllocateMemory(renderer->device, &alloc_info, NULL, image_memory);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	vkBindImageMemory(renderer->device, *image, *image_memory, 0);
	return (true);
}

void	transition_image_layout(t_renderer *renderer, VkImage image, VkFormat format, VkImageLayout old_layout, VkImageLayout new_layout, u_int32_t layer_count)
{
	VkCommandBuffer			command_buffer = begin_single_time_commands(renderer);
	VkPipelineStageFlags	source_stage;
	VkPipelineStageFlags	destination_stage;	
	VkImageMemoryBarrier	barrier = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
		.oldLayout = old_layout,
		.newLayout = new_layout,
		.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
		.image = image,
		.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
		.subresourceRange.baseMipLevel = 0,
		.subresourceRange.levelCount = 1,
		.subresourceRange.baseArrayLayer = 0,
		.subresourceRange.layerCount = layer_count,
		.srcAccessMask = 0,
		.dstAccessMask = 0,
	};
	if (new_layout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
	{
		barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
		if (format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT)
			barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
	}
	if (old_layout == VK_IMAGE_LAYOUT_UNDEFINED && new_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
	{
		barrier.srcAccessMask = 0;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		destination_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	else if (old_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && new_layout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	{
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    	barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

    	source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    	destination_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	}
	else if (old_layout == VK_IMAGE_LAYOUT_UNDEFINED && new_layout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
	{
		barrier.srcAccessMask = 0;
		barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
		source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		destination_stage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
	}
	else if (old_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && new_layout == VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL)
	{
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
		source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		destination_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	else
	{
		ERROR("unsupported layout transition");
		return ;
	}
	vkCmdPipelineBarrier(command_buffer, source_stage, destination_stage, 0, 0, 0, 0, 0, 1, &barrier);
	end_single_time_command(renderer, command_buffer);
}

void	copy_buffer_to_image(t_renderer *renderer, VkBuffer buffer, VkImage image, u_int32_t width, u_int32_t height)
{
	VkCommandBuffer		command_buffer = begin_single_time_commands(renderer);
	VkBufferImageCopy	region = {
		.bufferOffset = 0,
		.bufferRowLength = 0,
		.bufferImageHeight = 0,
		.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
		.imageSubresource.mipLevel = 0,
		.imageSubresource.baseArrayLayer = 0,
		.imageSubresource.layerCount = 1,
		.imageOffset = {0, 0, 0},
		.imageExtent = {width, height, 1},
	};
	vkCmdCopyBufferToImage(command_buffer, buffer, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
	end_single_time_command(renderer, command_buffer);
}

bool	create_image_view(t_renderer *renderer, VkImage image, VkFormat format, VkImageView *image_view, VkImageAspectFlags aspect_flags, VkImageViewType view_type, u_int32_t layer_count)
{
	VkImageViewCreateInfo	view_info = {
		.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
		.image = image,
		.viewType = view_type,
		.format = format,
		.subresourceRange = {
			.aspectMask = aspect_flags,
			.baseMipLevel = 0,
			.levelCount = 1,
			.baseArrayLayer = 0,
			.layerCount = layer_count,
		},
	};
	VkResult				result;
	result = vkCreateImageView(renderer->device, &view_info, NULL, image_view);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	return (true);
}

// int	create_texture_sampler(t_engine *engine, t_texture *texture)
// {
// 	VkPhysicalDeviceProperties	properties;
// 	vkGetPhysicalDeviceProperties(engine->physical_device, &properties);
// 	VkSamplerCreateInfo	sampler_info = {
// 		.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
// 		.magFilter = VK_FILTER_LINEAR,
// 		.minFilter = VK_FILTER_LINEAR,
// 		.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
// 		.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
// 		.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
// 		.anisotropyEnable = VK_TRUE,
// 		.maxAnisotropy = properties.limits.maxSamplerAnisotropy,
// 		.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
// 		.unnormalizedCoordinates = VK_FALSE,
// 		.compareEnable = VK_FALSE,
// 		.compareOp = VK_COMPARE_OP_ALWAYS,
// 		.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
// 		.mipLodBias = 0.0f,
// 		.minLod = 0.0f,
// 		.maxLod = 0.0f,
// 	};
// 	VkResult	result;
// 	result = vkCreateSampler(engine->device, &sampler_info, NULL, &texture->texture_sampler);
// 	if (result != VK_SUCCESS)
// 		return (print_error("Failed to create texture sampler", __FUNCTION__, __FILE__, __LINE__, result), 1);
// 	return (0);
// }
//
