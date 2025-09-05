/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:27:58 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 06:03:16 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

int	main(int ac, char **av)
{
	(void)ac;
	(void)av;

	t_engine	engine;

	init_renderer(&engine.renderer);
	
	destroy_renderer(&engine.renderer);
	return (0);
}
