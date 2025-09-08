/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   physical_device.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 03:41:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 04:38:15 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

t_queue_family_indices	find_queue_families(t_renderer *renderer, VkPhysicalDevice device)
{
	t_queue_family_indices	indices = {0};
	u_int32_t				queue_family_count = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, NULL);
	VkQueueFamilyProperties	queue_families[queue_family_count];
	vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, queue_families);
	for (int i = 0; i < queue_family_count; i++)
	{
		VkBool32	present_support = false;
		vkGetPhysicalDeviceSurfaceSupportKHR(device, i, renderer->surface, &present_support);
		if (queue_families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
			indices.graphics_family = (t_optional_uint32t){.is_set = 1, .value = i};
		if (present_support)
			indices.present_family = (t_optional_uint32t){.is_set = 1, .value = i};
	}
	return (indices);
}

bool isDeviceSuitable(VkPhysicalDevice device) {
    VkPhysicalDeviceProperties deviceProperties;
    VkPhysicalDeviceFeatures deviceFeatures;
    vkGetPhysicalDeviceProperties(device, &deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &deviceFeatures);
    return (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU &&
           deviceFeatures.geometryShader);
}

bool	pick_physical_device(t_renderer *renderer)
{
	uint32_t	device_count;
	vkEnumeratePhysicalDevices(renderer->instance, &device_count, NULL);
	if (device_count == 0)
		return (ERROR("Failed to find GPU with vulkan support"));
	VkPhysicalDevice	*devices = malloc(device_count * sizeof(VkPhysicalDevice));
	if (!devices)
		return (ERROR("MEMERR"));
	vkEnumeratePhysicalDevices(renderer->instance, &device_count, devices);
	for (uint32_t i = 0; i < device_count; i++)
	{
		if (isDeviceSuitable(devices[i]))
		{
			renderer->physical_device = devices[i];
			break ;
		}
	}
	if (renderer->physical_device == VK_NULL_HANDLE)
		return (ERROR("No device suitable"));
	return (true);
}
