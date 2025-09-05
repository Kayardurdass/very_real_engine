/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_distance.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:49:42 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:27:53 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

float	fvec3_distance(t_fvec3 a, t_fvec3 b)
{
	return (sqrtf(powf(b.x - a.x, 2) + powf(b.y - a.y, 2) + powf(b.z
				- a.z, 2)));
}
