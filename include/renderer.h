/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderer.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:59:16 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:47:15 by uanglade         ###   ########.fr       */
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

# define MAX_FRAMES_IN_FLIGHT 2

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
	VkImageView		*swap_chain_image_views;
	VkFramebuffer	*swap_chain_framebuffers;
	VkShaderModule	vert_shader_module;
	VkShaderModule	frag_shader_module;
	VkVertexInputBindingDescription		binding_description;
	VkVertexInputAttributeDescription	attribute_descriptions[5];
	VkPipelineLayout	pipeline_layout;
	VkRenderPass	render_pass;
	VkPipeline	graphics_pipeline;
	VkImageView	depth_image_view;
	VkImage	depth_image;
	VkDeviceMemory	depth_image_memory;
	VkCommandPool	command_pool;
	VkCommandBuffer	command_buffer[MAX_FRAMES_IN_FLIGHT];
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
bool	create_image_views(t_renderer *renderer);
void	destroy_swap_chain(t_renderer *renderer);
bool	create_swap_chain_framebuffers(t_renderer *renderer);
bool	create_depth_ressources(t_renderer *renderer);

bool	create_graphic_pipeline(t_renderer *renderer);
bool	create_render_pass(t_renderer *renderer);

bool	find_supported_formats(t_renderer *renderer, const VkFormat *candidates, int candidates_count, VkImageTiling tiling, VkFormatFeatureFlags features, VkFormat *format);
bool	find_depth_format(t_renderer *renderer, VkFormat *format);

void	end_single_time_command(t_renderer *renderer, VkCommandBuffer command_buffer);
VkCommandBuffer	begin_single_time_commands(t_renderer *renderer);
bool	create_command_buffer(t_renderer *renderer);
bool	create_command_pool(t_renderer *renderer);

bool	create_image_view(t_renderer *renderer, VkImage image, VkFormat format, VkImageView *image_view, VkImageAspectFlags aspect_flags, VkImageViewType view_type, u_int32_t layer_count);
bool	create_image(t_renderer *renderer, u_int32_t width, u_int32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage *image, VkDeviceMemory *image_memory, int array_layers);
void	transition_image_layout(t_renderer *renderer, VkImage image, VkFormat format, VkImageLayout old_layout, VkImageLayout new_layout, u_int32_t layer_count);

#endif
