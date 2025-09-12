/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:27:58 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 16:12:30 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "utils.h"

int	main(int ac, char **av)
{
	(void)ac;
	(void)av;
	t_engine	engine = {0};

	t_scene	scene;
	import_gltf_from_path(av[1], &scene);
	print_scene_info(&scene);
	if (!init_renderer(&engine.renderer))
		return (1);
	// while (!glfwWindowShouldClose(engine.renderer.window))
	{
		glfwPollEvents();
	}
	destroy_renderer(&engine.renderer);
	return (0);
}
