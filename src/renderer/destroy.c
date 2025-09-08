/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 07:03:25 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:17:53 by uanglade         ###   ########.fr       */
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
	vkDestroySwapchainKHR(renderer->device, renderer->swap_chain, NULL);
	vkDestroySurfaceKHR(renderer->instance, renderer->surface, NULL);
	vkDestroyDevice(renderer->device, NULL);
#ifdef DEBUG
	DestroyDebugUtilsMessengerEXT(renderer->instance, renderer->debug_messenger, NULL);
#endif
	vkDestroyInstance(renderer->instance, NULL);
	destroy_window(renderer->window);
}
