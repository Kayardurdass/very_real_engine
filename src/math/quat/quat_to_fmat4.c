/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quat_to_fmat4.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:13:48 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:24:43 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	quat_to_fmat4(t_quat q, t_fmat4 *m)
{
	float	norm;
	float	s;

	norm = fvec4_norm((t_fvec4){{q.x, q.y, q.z, q.w}});
	if (norm > 0.0f)
		s = 2.0f / norm;
	else
		s = 0.0f;
	m->raw[0][0] = 1.0f - s * q.y * q.y - s * q.z * q.z;
	m->raw[1][1] = 1.0f - s * q.x * q.x - s * q.z * q.z;
	m->raw[2][2] = 1.0f - s * q.x * q.x - s * q.y * q.y;
	m->raw[0][1] = s * q.x * q.y + s * q.w * q.z;
	m->raw[1][2] = s * q.y * q.z + s * q.w * q.x;
	m->raw[2][0] = s * q.x * q.z + s * q.w * q.y;
	m->raw[1][0] = s * q.x * q.y - s * q.w * q.z;
	m->raw[2][1] = s * q.y * q.z - s * q.w * q.x;
	m->raw[0][2] = s * q.x * q.z - s * q.w * q.y;
	m->raw[0][3] = 0.0f;
	m->raw[1][3] = 0.0f;
	m->raw[2][3] = 0.0f;
	m->raw[3][0] = 0.0f;
	m->raw[3][1] = 0.0f;
	m->raw[3][2] = 0.0f;
	m->raw[3][3] = 1.0f;
}
