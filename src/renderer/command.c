/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 22:31:13 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:35:23 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

bool	create_command_pool(t_renderer *renderer)
{
	t_queue_family_indices	queue_fqmily_indices = find_queue_families(renderer, renderer->physical_device);
	VkCommandPoolCreateInfo	pool_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
		.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
		.queueFamilyIndex = queue_fqmily_indices.graphics_family.value,
	};
	VkResult				result;
	result = vkCreateCommandPool(renderer->device, &pool_info, NULL, &renderer->command_pool);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	return (true);
}

bool	create_command_buffer(t_renderer *renderer)
{
	VkCommandBufferAllocateInfo	alloc_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
		.commandPool = renderer->command_pool,
		.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
		.commandBufferCount = MAX_FRAMES_IN_FLIGHT,
	};
	VkResult					result;
	result = vkAllocateCommandBuffers(renderer->device, &alloc_info, renderer->command_buffer);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	return (true);
}

VkCommandBuffer	begin_single_time_commands(t_renderer *renderer)
{
	VkCommandBufferAllocateInfo	alloc_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
		.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
		.commandPool = renderer->command_pool,
		.commandBufferCount = 1,
	};
	VkCommandBuffer				command_buffer;
	vkAllocateCommandBuffers(renderer->device, &alloc_info, &command_buffer);
	VkCommandBufferBeginInfo	begin_info = {
		.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
		.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
	};
	vkBeginCommandBuffer(command_buffer, &begin_info);
	return (command_buffer);
}

void	end_single_time_command(t_renderer *renderer, VkCommandBuffer command_buffer)
{
	vkEndCommandBuffer(command_buffer);
	VkSubmitInfo	submit_info = {
		.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
		.commandBufferCount = 1,
		.pCommandBuffers = &command_buffer
	};
	vkQueueSubmit(renderer->graphics_queue, 1, &submit_info, VK_NULL_HANDLE);
	vkQueueWaitIdle(renderer->graphics_queue);
	vkFreeCommandBuffers(renderer->device, renderer->command_pool, 1, &command_buffer);
}
