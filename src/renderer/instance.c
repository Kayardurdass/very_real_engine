/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   instance.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 07:08:09 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 04:19:19 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
# include "utils.h"

bool	get_instance_extensions()
{
	uint32_t				count = 0;
	vkEnumerateInstanceExtensionProperties(NULL, &count, NULL);
	VkExtensionProperties	extensions[count];
	vkEnumerateInstanceExtensionProperties(NULL, &count, extensions);
	printf("Available extensions: \n");
	for (uint32_t i = 0; i < count; i++)
		printf("\t- %s, Version: %d\n", extensions[i].extensionName, extensions[i].specVersion);
	return (true);
}

const char	**get_extensions(uint32_t *count)
{
	const char	**glfw_extensions;
	uint32_t	glfw_extension_count;
	glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_extension_count);
	const char	**extensions = malloc((glfw_extension_count + 1) * sizeof(char**));
	if (!extensions)
		return (ERROR("MEMERR"), NULL);
	for (uint32_t i = 0; i < glfw_extension_count; i++)
	{
		extensions[i] = ft_strdup(glfw_extensions[i]);
		if (!extensions[i])
			return (ERROR("MEMERR"), NULL);
	}
	extensions[glfw_extension_count] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
	*count = glfw_extension_count + 1;
	return (extensions);

}

bool	create_instance(t_renderer *renderer)
{
#ifdef DEBUG
	if (!check_validation_layer_support())
		return (ERROR("could not create instance validation layer missing"));
#endif
	VkApplicationInfo app_info = {
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.pApplicationName = "VeryRealEngine",
		.applicationVersion = VK_MAKE_VERSION(1, 0, 0),
		.pEngineName = "No Engine",
		.engineVersion = VK_MAKE_VERSION(1, 0, 0),
		.apiVersion = VK_API_VERSION_1_0,};
	get_instance_extensions();
	uint32_t	count;
	const char	**extensions = get_extensions(&count);
	if (!extensions)
		return (ERROR("Failed to get extensions"));
	VkInstanceCreateInfo create_info = {
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pApplicationInfo = &app_info,
		.enabledExtensionCount = count,
		.ppEnabledExtensionNames = extensions,
#ifdef DEBUG
		.enabledLayerCount = g_required_validation_layers_count,
		.ppEnabledLayerNames = g_required_validation_layers,
#else
		.enabledLayerCount = 0,
#endif
		};
	VkResult	result = vkCreateInstance(&create_info, NULL, &renderer->instance);
	if (result != VK_SUCCESS)
		return (ERROR(string_VkResult(result)));
	return (true);
}
