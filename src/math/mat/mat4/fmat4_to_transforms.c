/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_to_transforms.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 13:05:11 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:47:51 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

static void	fmat4_to_quat2(t_fmat4 m, t_quat *q)
{
	float	s;

	if (m.raw[1][1] > m.raw[2][2])
	{
		s = sqrtf(1.0f + m.raw[1][1] - m.raw[0][0] - m.raw[2][2]) * 2.0f;
		q->w = (m.raw[0][2] - m.raw[2][0]) / s;
		q->x = (m.raw[0][1] + m.raw[1][0]) / s;
		q->y = 0.25f * s;
		q->z = (m.raw[1][2] + m.raw[2][1]) / s;
	}
	else
	{
		s = sqrtf(1.0f + m.raw[2][2] - m.raw[0][0] - m.raw[1][1]) * 2.0f;
		q->w = (m.raw[1][0] - m.raw[0][1]) / s;
		q->x = (m.raw[0][2] + m.raw[2][0]) / s;
		q->y = (m.raw[1][2] + m.raw[2][1]) / s;
		q->z = 0.25f * s;
	}
}

static void	fmat4_to_quat(t_fmat4 m, t_quat *q)
{
	float	trace;
	float	s;

	fmat4_normalize(&m);
	trace = fmat4_trace(m);
	if (trace > 0.0f)
	{
		s = sqrtf(trace + 1.0f) * 2.0f;
		q->w = 0.25f * s;
		q->x = (m.raw[2][1] - m.raw[1][2]) / s;
		q->y = (m.raw[0][2] - m.raw[2][0]) / s;
		q->z = (m.raw[1][0] - m.raw[0][1]) / s;
	}
	else if ((m.raw[0][0] > m.raw[1][1]) && (m.raw[0][0] > m.raw[2][2]))
	{
		s = sqrtf(1.0f + m.raw[0][0] - m.raw[1][1] - m.raw[2][2]) * 2.0f;
		q->w = (m.raw[2][1] - m.raw[1][2]) / s;
		q->x = 0.25f * s;
		q->y = (m.raw[0][1] + m.raw[1][0]) / s;
		q->z = (m.raw[0][2] + m.raw[2][0]) / s;
	}
	else if (m.raw[1][1] > m.raw[2][2])
		fmat4_to_quat2(m, q);
}

void	fmat4_to_transforms(t_fmat4 m, t_fvec3 *pos, t_fvec3 *scale,
															t_quat *rotation)
{
	pos->x = m.raw[0][3];
	pos->y = m.raw[1][3];
	pos->z = m.raw[2][3];
	scale->x = sqrtf(m.raw[0][0] * m.raw[0][0] + m.raw[1][0] * m.raw[1][0]
			+ m.raw[2][0] * m.raw[2][0]);
	scale->y = sqrtf(m.raw[0][1] * m.raw[0][1] + m.raw[1][1] * m.raw[1][1]
			+ m.raw[2][1] * m.raw[2][1]);
	scale->z = sqrtf(m.raw[0][2] * m.raw[0][2] + m.raw[1][2] * m.raw[1][2]
			+ m.raw[2][2] * m.raw[2][2]);
	fmat4_to_quat(m, rotation);
}
