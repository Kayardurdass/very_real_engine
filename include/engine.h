/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 05:28:54 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 06:00:35 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_H
# define ENGINE_H

# include "gltf_loader.h"
# include "libftmath.h"
# include "libft.h"
# include "renderer.h"

typedef struct s_engine
{
	t_renderer	renderer;
}	t_engine;

#endif
