/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quat_from_axis_angle.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 18:37:43 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/23 18:40:58 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	quat_from_axis_angle(t_fvec3 axis, float angle, t_quat *q)
{
	float	s;

	fvec3_normalize(&axis);
	s = sinf(angle * 0.5f);
	q->w = cosf(angle * 0.5f);
	q->x = axis.x * s;
	q->y = axis.y * s;
	q->z = axis.z * s;
}
