/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perspective_fmat4.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 19:08:52 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/18 03:35:00 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

// norminette de con dcp on chancge pas de fov ni de far & near plane
void	perspective_fmat4(float aspect, t_fmat4 *m)
{
	float	f;
	float	near;
	float	far;

	fmat4_fill(m, 0.0f);
	near = 0.1f;
	far = 50.0f;
	f = 1.0f / tanf(frad(60.0f) * 0.5f);
	m->raw[0][0] = f / aspect;
	m->raw[1][1] = f;
	m->raw[2][2] = (far + near) / (near - far);
	m->raw[3][2] = -1.0f;
	m->raw[2][3] = (2 * far * near) / (near - far);
}
