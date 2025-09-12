/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_chain.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 04:49:55 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:49:21 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

t_swapchain_support_details	query_swap_chain_support(t_renderer *renderer, VkPhysicalDevice device)
{
	t_swapchain_support_details	ret = {0};
	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, renderer->surface, &ret.capibilities);
	u_int32_t	count;
	vkGetPhysicalDeviceSurfaceFormatsKHR(device, renderer->surface, &count, NULL);
	if (count)
	{
		ret.formats = (VkSurfaceFormatKHR*)malloc(count * sizeof(VkSurfaceCapabilitiesKHR));
		ret.formats_count = count;
		vkGetPhysicalDeviceSurfaceFormatsKHR(device, renderer->surface, &count, ret.formats);
	}
	vkGetPhysicalDeviceSurfacePresentModesKHR(device, renderer->surface, &count, NULL);
	if (count)
	{
		ret.present_modes = (VkPresentModeKHR*)malloc(count * sizeof(VkPresentModeKHR));
		ret.present_modes_count = count;
		vkGetPhysicalDeviceSurfacePresentModesKHR(device, renderer->surface, &count, ret.present_modes);
	}
	return (ret);
}

VkSurfaceFormatKHR	choose_swap_surface_format(const VkSurfaceFormatKHR *available_formats, int available_formats_count)
{
	for (int i = 0; i < available_formats_count; i++)
		if (available_formats[i].format == VK_FORMAT_B8G8R8A8_SRGB && available_formats[i].colorSpace == VK_COLORSPACE_SRGB_NONLINEAR_KHR)
			return (available_formats[i]);
	return (available_formats[0]);
}

VkPresentModeKHR	choose_swap_present_mode(const VkPresentModeKHR *available_present_modes, int available_present_modes_count)
{
	for (int i = 0; i < available_present_modes_count; i++)
		if (available_present_modes[i] == VK_PRESENT_MODE_MAILBOX_KHR)
			return (available_present_modes[i]);
	return (VK_PRESENT_MODE_FIFO_KHR);
}

VkExtent2D	choose_swap_extent(t_renderer *renderer, const VkSurfaceCapabilitiesKHR *capabilities)
{
	if (capabilities->currentExtent.width != INT_MAX && capabilities->currentExtent.width < 0)
		return (capabilities->currentExtent);
	else
	{
		int	width, height;
		glfwGetFramebufferSize(renderer->window, &width, &height);
		VkExtent2D	actual_extent = {
			.width = width,
			.height = height
		};
		actual_extent.width = iclamp(actual_extent.width, capabilities->minImageExtent.width, capabilities->maxImageExtent.width);
		actual_extent.height = iclamp(actual_extent.height, capabilities->minImageExtent.height, capabilities->maxImageExtent.height);
		return (actual_extent);
	}
}

bool	create_swap_chain(t_renderer *renderer)
{
	t_swapchain_support_details	swap_chain_support_details = query_swap_chain_support(renderer, renderer->physical_device);
	VkSurfaceFormatKHR			surface_format = choose_swap_surface_format(swap_chain_support_details.formats, swap_chain_support_details.formats_count);
	VkPresentModeKHR			present_mode = choose_swap_present_mode(swap_chain_support_details.present_modes, swap_chain_support_details.present_modes_count);
	VkExtent2D					extent = choose_swap_extent(renderer, &swap_chain_support_details.capibilities);
	u_int32_t					image_count = swap_chain_support_details.capibilities.minImageCount + 1;
	free(swap_chain_support_details.present_modes);
	free(swap_chain_support_details.formats);
	if (swap_chain_support_details.capibilities.maxImageCount > 0 && image_count > swap_chain_support_details.capibilities.maxImageCount)
		image_count = swap_chain_support_details.capibilities.maxImageCount;
	VkSwapchainCreateInfoKHR	create_info = {
		.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
		.surface = renderer->surface,
		.minImageCount = image_count,
		.imageFormat = surface_format.format,
		.imageColorSpace = surface_format.colorSpace,
		.imageExtent = extent,
		.imageArrayLayers = 1,
		.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
		.preTransform = swap_chain_support_details.capibilities.currentTransform,
		.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
		.presentMode = present_mode,
		.clipped = VK_TRUE,
		.oldSwapchain = VK_NULL_HANDLE,
	};
	t_queue_family_indices	indices = find_queue_families(renderer, renderer->physical_device);
	if (indices.graphics_family.value != indices.present_family.value)
	{
		create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
		create_info.queueFamilyIndexCount = 2;
		create_info.pQueueFamilyIndices = (u_int32_t[2]){indices.graphics_family.value, indices.present_family.value};
	}
	else
	{
		create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		create_info.queueFamilyIndexCount = 0;
		create_info.pQueueFamilyIndices = NULL;
	}
	VkResult	result;
	result = vkCreateSwapchainKHR(renderer->device, &create_info, NULL, &renderer->swap_chain);
	if (result != VK_SUCCESS)
		return (ERROR("Failed to create swapchain"));
	vkGetSwapchainImagesKHR(renderer->device, renderer->swap_chain, &image_count, NULL);
	renderer->swap_chain_image_count = image_count;
	renderer->swap_chain_images = (VkImage*)malloc(image_count * sizeof(VkImage));
	vkGetSwapchainImagesKHR(renderer->device, renderer->swap_chain, &image_count, renderer->swap_chain_images);
	renderer->swap_chain_image_format = surface_format.format;
	renderer->swap_chain_image_extent = extent;
	return (true);
}

bool	create_image_views(t_renderer *renderer)
{
	renderer->swap_chain_image_views = ft_calloc(renderer->swap_chain_image_count, sizeof(VkImageView));
	if (!renderer->swap_chain_image_views)
		return (ERROR("MEMERR"));
	for (uint32_t i = 0; i < renderer->swap_chain_image_count; i++)
	{
		VkImageViewCreateInfo	create_info = {
			.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
			.image = renderer->swap_chain_images[i],
			.viewType = VK_IMAGE_VIEW_TYPE_2D,
			.format = renderer->swap_chain_image_format,
			.components.r = VK_COMPONENT_SWIZZLE_IDENTITY,
			.components.g = VK_COMPONENT_SWIZZLE_IDENTITY,
			.components.b = VK_COMPONENT_SWIZZLE_IDENTITY,
			.components.a = VK_COMPONENT_SWIZZLE_IDENTITY,
			.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
			.subresourceRange.baseMipLevel = 0,
			.subresourceRange.levelCount = 1,
			.subresourceRange.baseArrayLayer = 0,
			.subresourceRange.layerCount = 1,
		};
		VkResult result = vkCreateImageView(renderer->device, &create_info, NULL, &renderer->swap_chain_image_views[i]);
		if (result != VK_SUCCESS)
			return (ERROR(string_VkResult(result)));
	}
	return (true);
}

bool	create_swap_chain_framebuffers(t_renderer *renderer)
{
	renderer->swap_chain_framebuffers = ft_calloc(renderer->swap_chain_image_count, sizeof(VkFramebuffer));
	for (uint32_t i = 0; i < renderer->swap_chain_image_count; i++)
	{
		VkImageView	attachments[] = {renderer->swap_chain_image_views[i], renderer->depth_image_view};
		VkFramebufferCreateInfo	create_info = {
			.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
			.renderPass = renderer->render_pass,
			.attachmentCount = 2,
			.pAttachments = attachments,
			.width = renderer->swap_chain_image_extent.width,
			.height = renderer->swap_chain_image_extent.height,
			.layers = 1,
		};
		VkResult	result = vkCreateFramebuffer(renderer->device, &create_info, NULL, &renderer->swap_chain_framebuffers[i]);
		if (result != VK_SUCCESS)
			return (ERROR(string_VkResult(result)));
	}
	return (true);
}

bool	has_stencil_component(VkFormat format)
{
	return (format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT);
}

bool	create_depth_ressources(t_renderer *renderer)
{
	VkFormat	depth_format;
	find_depth_format(renderer, &depth_format);
	if (!create_image(renderer, renderer->swap_chain_image_extent.width, renderer->swap_chain_image_extent.height, depth_format, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &renderer->depth_image, &renderer->depth_image_memory, 1))
		return (ERROR("Failed to create depth image"));
	if (!create_image_view(renderer, renderer->depth_image, depth_format, &renderer->depth_image_view, VK_IMAGE_ASPECT_DEPTH_BIT, VK_IMAGE_VIEW_TYPE_2D, 1))
		return (ERROR("failed to create depth image view"));
	transition_image_layout(renderer, renderer->depth_image, depth_format, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, 1);
	return (true);
}

void	destroy_swap_chain(t_renderer *renderer)
{
	vkDestroyImageView(renderer->device, renderer->depth_image_view, NULL);
	vkDestroyImage(renderer->device, renderer->depth_image, NULL);
	vkFreeMemory(renderer->device, renderer->depth_image_memory, NULL);
	for (uint32_t i = 0; i < renderer->swap_chain_image_count; i++)
	{
		vkDestroyFramebuffer(renderer->device, renderer->swap_chain_framebuffers[i], NULL);
		vkDestroyImageView(renderer->device, renderer->swap_chain_image_views[i], NULL);
	}
	vkDestroySwapchainKHR(renderer->device, renderer->swap_chain, NULL);
}
