/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aabb_center.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 11:15:06 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/07 11:16:06 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	aabb_center(t_aabb aabb, t_fvec3 *p)
{
	p->x = (aabb.min_x + aabb.max_x) / 2;
	p->y = (aabb.min_y + aabb.max_y) / 2;
	p->z = (aabb.min_z + aabb.max_z) / 2;
}
