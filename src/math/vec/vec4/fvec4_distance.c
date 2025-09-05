/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec4_distance.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 19:05:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:23:34 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

float	fvec4_distance(t_fvec4 *a, t_fvec4 *b)
{
	return (sqrtf(powf(b->x - a->x, 2) + powf(b->y - a->y, 2)
			+ powf(b->z - a->z, 2) + powf(b->w - a->w, 2)));
}
