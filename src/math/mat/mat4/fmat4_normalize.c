/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_normalize.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 13:19:42 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:25:41 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat4_normalize(t_fmat4 *m)
{
	t_fvec3	scale;

	scale.x = sqrtf(m->raw[0][0] * m->raw[0][0] + m->raw[1][0] * m->raw[1][0]
			+ m->raw[2][0] * m->raw[2][0]);
	scale.y = sqrtf(m->raw[0][1] * m->raw[0][1] + m->raw[1][1] * m->raw[1][1]
			+ m->raw[2][1] * m->raw[2][1]);
	scale.z = sqrtf(m->raw[0][2] * m->raw[0][2] + m->raw[1][2] * m->raw[1][2]
			+ m->raw[2][2] * m->raw[2][2]);
	m->raw[0][0] = m->raw[0][0] / scale.x;
	m->raw[0][1] = m->raw[0][1] / scale.y;
	m->raw[0][2] = m->raw[0][2] / scale.z;
	m->raw[1][0] = m->raw[1][0] / scale.x;
	m->raw[1][1] = m->raw[1][1] / scale.y;
	m->raw[1][2] = m->raw[1][2] / scale.z;
	m->raw[2][0] = m->raw[2][0] / scale.x;
	m->raw[2][1] = m->raw[2][1] / scale.y;
	m->raw[2][2] = m->raw[2][2] / scale.z;
}
