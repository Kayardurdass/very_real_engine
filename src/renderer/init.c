/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 07:02:56 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:13:52 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

bool	init_renderer(t_renderer *renderer)
{
	if (!create_window(renderer)
		|| !create_instance(renderer)
		|| !create_surface(renderer)
		|| !setup_debug_messenger(renderer)
		|| !pick_physical_device(renderer)
		|| !create_logical_device(renderer)
		|| !create_swap_chain(renderer))
		return (ERROR("failed to initialize renderer"));
	return (1);
}
