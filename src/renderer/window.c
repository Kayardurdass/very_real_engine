/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 22:49:34 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 14:27:06 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

bool	create_window(t_renderer *renderer)
{
	if (!glfwInit())
		return (ERROR("Failed to initialize glfw"));
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	// glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	renderer->window = glfwCreateWindow(800, 600, "VeryRealEngine", NULL, NULL);
	if (!renderer->window)
		return (ERROR("Failed to create window"));
	return (true);
}

bool	create_surface(t_renderer *renderer)
{
	VkResult	result = glfwCreateWindowSurface(renderer->instance, renderer->window, NULL, &renderer->surface);
	if (result != VK_SUCCESS)
		return (ERROR("failed to create surface"));
	return (true);
}

void	destroy_window(GLFWwindow *window)
{
	glfwDestroyWindow(window);
	glfwTerminate();
}
