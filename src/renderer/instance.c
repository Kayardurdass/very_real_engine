/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   instance.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 07:08:09 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 07:11:25 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"

static void	get_extension_support()
{
	uint32_t	extension_count;
	uint32_t	i;

	vkEnumerateInstanceExtensionProperties(NULL, &extension_count, NULL);
	VkExtensionProperties	extensions[extension_count];
	vkEnumerateInstanceExtensionProperties(NULL, &extension_count, extensions);
	printf("Available extensions: \n");
	i = -1;
	while (++i < extension_count)
		printf("\t%s\n", extensions[i].extensionName);
}

static int	create_instance(t_engine *engine)
{
}
int	create_vulkan_instance(t_renderer *renderer)
{
	VkApplicationInfo		app_info = {
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.pApplicationName = engine->window_param.name,
		.applicationVersion = VK_MAKE_VERSION(1, 0, 0),
		.pEngineName = "No engine",
		.engineVersion = VK_MAKE_VERSION(1, 0, 0),
		.apiVersion = VK_API_VERSION_1_0
	};
	VkInstanceCreateInfo	create_info = {
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pApplicationInfo = &app_info
	};
	VkResult	result;
	
	get_extension_support();
	get_required_extensions(engine, &create_info);
	result = vkCreateInstance(&create_info, NULL, &engine->instance);
	if (result != VK_SUCCESS)
	{
		print_error("Failed to create instance", __FUNCTION__, __FILE__, __LINE__, result);
		return (1);
	}
	free((void**)create_info.ppEnabledExtensionNames);
	return (0);
}
