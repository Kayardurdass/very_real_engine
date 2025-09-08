/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_layers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 22:42:18 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 03:41:20 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

static VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
	VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    void* pUserData)
{
	(void)pUserData;
	if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
	{
		if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
			fprintf(stderr, "WARNING: ");
		if (messageSeverity == VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
			fprintf(stderr, "ERROR: ");
		switch (messageType)
		{
		case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
			fprintf(stderr, "General info: ");
			break ;
		case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
			fprintf(stderr, "Possible mistake / violation of spec: ");
			break ;
		case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
			fprintf(stderr, "Non optimal use: ");
			break ;
		}
		fprintf(stderr, "%s\n", pCallbackData->pMessage);
	}
	return (0);
}

VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger) {
    PFN_vkCreateDebugUtilsMessengerEXT func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    if (func != NULL) {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    } else {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

bool	setup_debug_messenger(t_renderer *renderer)
{
#ifdef DEBUG
	VkDebugUtilsMessengerCreateInfoEXT createInfo = {
		.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
		.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
		.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
		.pfnUserCallback = debug_callback,
		.pUserData = NULL,};
	VkResult	result = CreateDebugUtilsMessengerEXT(renderer->instance, &createInfo, NULL, &renderer->debug_messenger);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
#endif
	return (true);
}

bool	check_validation_layer_support()
{
	uint32_t			layer_count;
	vkEnumerateInstanceLayerProperties(&layer_count, NULL);
	VkLayerProperties	*available_layers;
	available_layers = malloc(layer_count * sizeof(VkLayerProperties));
	vkEnumerateInstanceLayerProperties(&layer_count, available_layers);
	printf("Available layers\n");
	for (uint32_t i = 0; i < layer_count; i++)
	{
		printf("\t- %s, Version: %d\n", available_layers[i].layerName, available_layers[i].implementationVersion);
		printf("\t- Description: %s\n", available_layers[i].description);
	}
	for (uint32_t i = 0; i < g_required_validation_layers_count; i++)
	{
		uint32_t	j = 0;
		for (j = 0; j < layer_count; j++)
		{
			if (!ft_strcmp(g_required_validation_layers[i], available_layers[j].layerName))
				break ;
		}
		if (j == layer_count)
			return (ERROR(g_required_validation_layers[i]));
	}
	return (true);
}
