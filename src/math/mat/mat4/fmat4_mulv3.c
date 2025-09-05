/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_mulv3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 17:00:29 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/30 16:37:00 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat4_mulv3(t_fmat4 m, t_fvec3 v, float s, t_fvec3 *dest)
{
	t_fvec4	in;
	t_fvec4	out;

	in = (t_fvec4){.x = v.x, .y = v.y, .z = v.z, .w = s};
	out.x = m.raw[0][0] * in.x + m.raw[0][1] * in.y + m.raw[0][2] * in.z
		+ m.raw[0][3] * in.w;
	out.y = m.raw[1][0] * in.x + m.raw[1][1] * in.y + m.raw[1][2] * in.z
		+ m.raw[1][3] * in.w;
	out.z = m.raw[2][0] * in.x + m.raw[2][1] * in.y + m.raw[2][2] * in.z
		+ m.raw[2][3] * in.w;
	out.w = m.raw[3][0] * in.x + m.raw[3][1] * in.y + m.raw[3][2] * in.z
		+ m.raw[3][3] * in.w;
	dest->x = out.x;
	dest->y = out.y;
	dest->z = out.z;
}
