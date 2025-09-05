/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quat_rotatev.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 18:43:19 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/23 18:48:03 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	quat_rotatev(t_quat q, t_fvec3 v, t_fvec3 *dest)
{
	t_quat	v_quat;
	t_quat	qv;
	t_quat	q_conj;
	t_quat	res;

	v_quat = (t_quat){.x = v.x, .y = v.y, .z = v.z, .w = 0.0f};
	quat_mul(q, v_quat, &qv);
	q_conj = (t_quat){.w = q.w, .x = -q.x, .y = -q.y, .z = -q.z};
	quat_mul(qv, q_conj, &res);
	dest->x = res.x;
	dest->y = res.y;
	dest->z = res.z;
}
