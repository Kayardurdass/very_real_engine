/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quat_to_view.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 16:56:28 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:23:59 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	quat_to_view(t_fvec3 eye, t_quat q, t_fmat4 *m)
{
	t_fvec3	v;

	fvec4_normalize((t_fvec4 *)&q);
	quat_to_fmat4(q, m);
	v = (t_fvec3){.x = m->raw[3][0], .y = m->raw[3][1], .z = m->raw[3][2]};
	fmat4_mulv3(*m, eye, 1.0f, &v);
	m->raw[0][3] = -v.raw[0];
	m->raw[1][3] = -v.raw[1];
	m->raw[2][3] = -v.raw[2];
}
