/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderer.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:59:16 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 07:09:43 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERER_H
# define RENDERER_H

#include <vulkan/vulkan.h>
#include <stdio.h>

typedef struct s_renderer
{
	VkInstance	instance;
}	t_renderer;

int	init_renderer(t_renderer *renderer);
int	destroy_renderer(t_renderer *renderer);

#endif
