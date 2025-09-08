/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logic_device.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 03:52:46 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 04:48:18 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

bool	create_logical_device(t_renderer *renderer)
{
	t_queue_family_indices	indices = find_queue_families(renderer, renderer->physical_device);
	float	queue_priority = 1.0f;
	VkDeviceQueueCreateInfo queueCreateInfos[2];
	queueCreateInfos[0] = (VkDeviceQueueCreateInfo){
		.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
		.queueFamilyIndex = indices.graphics_family.value,
		.queueCount = 1,
		.pQueuePriorities = &queue_priority};
	queueCreateInfos[1] = (VkDeviceQueueCreateInfo){
		.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
		.queueFamilyIndex = indices.present_family.value,
		.queueCount = 1,
		.pQueuePriorities = &queue_priority};
	VkPhysicalDeviceFeatures deviceFeatures = {0};
	VkDeviceCreateInfo createInfo = {
		.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
		.pEnabledFeatures = &deviceFeatures,
		.pQueueCreateInfos = queueCreateInfos,
		.queueCreateInfoCount = 2,
		.enabledExtensionCount = g_required_extensions_count,
		.ppEnabledExtensionNames = g_required_extensions,
#ifdef DEBUG
		.enabledLayerCount = 1,
		.ppEnabledLayerNames = g_required_validation_layers,
#else
		.enabledExtensionCount = 0,
#endif
	};
	VkResult result = vkCreateDevice(renderer->physical_device, &createInfo, NULL, &renderer->device);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	vkGetDeviceQueue(renderer->device, indices.graphics_family.value, 0, &renderer->graphics_queue);
	return (true);
}
