/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transform_to_fmat4.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 23:32:06 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/15 07:30:24 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat4_make_rotation_quat(t_quat q, t_fmat4 *m)
{
	m->m00 = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);
	m->m01 = 2.0f * (q.x * q.y - q.w * q.z);
	m->m02 = 2.0f * (q.x * q.z + q.w * q.y);
	m->m03 = 0.0f;
	m->m10 = 2.0f * (q.x * q.y + q.w * q.z);
	m->m11 = 1.0f - 2.0f * (q.x * q.x + q.z * q.z);
	m->m12 = 2.0f * (q.y * q.z - q.w * q.x);
	m->m13 = 0.0f;
	m->m20 = 2.0f * (q.z * q.z - q.w * q.y);
	m->m21 = 2.0f * (q.y * q.z + q.w * q.x);
	m->m22 = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
	m->m23 = 0.0f;
	m->m30 = 0.0f;
	m->m31 = 0.0f;
	m->m32 = 0.0f;
	m->m33 = 1.0f;
}

void	fmat4_make_scale(t_fvec3 scale, t_fmat4 *m)
{
	fmat4_identity(m);
	m->m00 = scale.x;
	m->m11 = scale.y;
	m->m22 = scale.z;
}

void	fmat4_make_translation(t_fvec3 translation, t_fmat4 *m)
{
	fmat4_identity(m);
	m->m03 = translation.x;
	m->m13 = translation.y;
	m->m23 = translation.z;
}

void	transform_to_fmat4(t_quat q, t_fvec3 trs, t_fvec3 scale, t_fmat4 *dest)
{
	t_fmat4	rotm;
	t_fmat4	scalem;
	t_fmat4	transm;
	t_fmat4	tmp;

	fmat4_make_rotation_quat(q, &rotm);
	fmat4_make_scale(scale, &scalem);
	fmat4_make_translation(trs, &transm);
	fmat4_mul(rotm, scalem, &tmp);
	fmat4_mul(tmp, transm, dest);
}
