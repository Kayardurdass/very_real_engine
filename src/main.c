/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:27:58 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:17:21 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "utils.h"

int	main(int ac, char **av)
{
	(void)ac;
	(void)av;
	t_engine	engine = {0};

	if (!init_renderer(&engine.renderer))
		return (1);
	// while (!glfwWindowShouldClose(engine.renderer.window))
	{
		glfwPollEvents();
	}
	destroy_renderer(&engine.renderer);
	return (0);
}
