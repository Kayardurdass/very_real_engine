/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderer.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:59:16 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:00:17 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERER_H
# define RENDERER_H

# define GLFW_INCLUDE_VULKAN
# define VK_USE_PLATFORM_WAYLAND_KHR
# include <GLFW/glfw3.h>
# define GLFW_EXPOSE_NATIVE_WAYLAND
# include <GLFW/glfw3native.h>
# include <vulkan/vulkan.h>
# include <vulkan/vk_enum_string_helper.h>
# include <stdio.h>
# include "types.h"
# include "libft.h"
# include "libftmath.h"

static const char *g_required_validation_layers[] = {
	"VK_LAYER_KHRONOS_validation",
};
static uint32_t	g_required_validation_layers_count = 1;

static const char *g_required_extensions[] = {
	VK_KHR_SWAPCHAIN_EXTENSION_NAME,
};
static uint32_t	g_required_extensions_count = 1;

typedef struct s_optional_uint32t
{
	int			is_set;
	u_int32_t	value;
} t_optional_uint32t;

typedef struct s_queue_family_indices
{
	t_optional_uint32t	graphics_family;
	t_optional_uint32t	present_family;
}	t_queue_family_indices;

typedef struct s_swapchain_support_details
{
	VkSurfaceCapabilitiesKHR	capibilities;
	VkSurfaceFormatKHR			*formats;
	int							formats_count;
	VkPresentModeKHR			*present_modes;
	int							present_modes_count;
}	t_swapchain_support_details;

typedef struct s_renderer
{
	VkInstance	instance;
	VkDebugUtilsMessengerEXT	debug_messenger;
	VkPhysicalDevice	physical_device;
	GLFWwindow	*window;
	VkDevice	device;
	VkQueue		graphics_queue;
	VkQueue		present_queue;
	VkSurfaceKHR	surface;
	VkSwapchainKHR	swap_chain;
	VkImage			*swap_chain_images;
	uint32_t		swap_chain_image_count;
	VkFormat		swap_chain_image_format;
	VkExtent2D		swap_chain_image_extent;
}	t_renderer;

bool	init_renderer(t_renderer *renderer);
void	destroy_renderer(t_renderer *renderer);

bool	create_window(t_renderer *renderer);
void	destroy_window(GLFWwindow *window);
bool	create_surface(t_renderer *renderer);

bool	create_instance(t_renderer *renderer);

bool	check_validation_layer_support();
bool	setup_debug_messenger(t_renderer *renderer);

bool	pick_physical_device(t_renderer *renderer);
t_queue_family_indices	find_queue_families(t_renderer *renderer, VkPhysicalDevice device);

bool	create_logical_device(t_renderer *renderer);

bool	create_swap_chain(t_renderer *renderer);

#endif
