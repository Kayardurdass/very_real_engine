/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 07:03:25 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:51:12 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"

void DestroyDebugUtilsMessengerEXT(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator) {
    PFN_vkDestroyDebugUtilsMessengerEXT func = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    if (func != NULL) {
        func(instance, debugMessenger, pAllocator);
    }
}

void	destroy_renderer(t_renderer *renderer)
{
    vkDestroyShaderModule(renderer->device, renderer->frag_shader_module, NULL);
    vkDestroyShaderModule(renderer->device, renderer->vert_shader_module, NULL);
	vkDestroyPipeline(renderer->device, renderer->graphics_pipeline, NULL);
    vkDestroyPipelineLayout(renderer->device, renderer->pipeline_layout, NULL);
	vkDestroyRenderPass(renderer->device, renderer->render_pass, NULL);
	destroy_swap_chain(renderer);
	free(renderer->swap_chain_framebuffers);
	vkDestroySurfaceKHR(renderer->instance, renderer->surface, NULL);
	vkDestroyCommandPool(renderer->device, renderer->command_pool, NULL);
	vkDestroyDevice(renderer->device, NULL);
#ifdef DEBUG
	DestroyDebugUtilsMessengerEXT(renderer->instance, renderer->debug_messenger, NULL);
#endif
	vkDestroyInstance(renderer->instance, NULL);
	destroy_window(renderer->window);
}
