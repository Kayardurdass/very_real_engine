/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_mul.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 22:56:05 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/21 07:55:53 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

static inline void	fmat4_mul2(t_fmat4 m1, t_fmat4 m2, t_fmat4 *dest)
{
	dest->raw[3][0] = m1.raw[3][0] * m2.raw[0][0] + m1.raw[3][1] * m2.raw[1][0]
		+ m1.raw[3][2] * m2.raw[2][0] + m1.raw[3][3] * m2.raw[3][0];
	dest->raw[3][1] = m1.raw[3][0] * m2.raw[0][1] + m1.raw[3][1] * m2.raw[1][1]
		+ m1.raw[3][2] * m2.raw[2][1] + m1.raw[3][3] * m2.raw[3][1];
	dest->raw[3][2] = m1.raw[3][0] * m2.raw[0][2] + m1.raw[3][1] * m2.raw[1][2]
		+ m1.raw[3][2] * m2.raw[2][2] + m1.raw[3][3] * m2.raw[3][2];
	dest->raw[3][3] = m1.raw[3][0] * m2.raw[0][3] + m1.raw[3][1] * m2.raw[1][3]
		+ m1.raw[3][2] * m2.raw[2][3] + m1.raw[3][3] * m2.raw[3][3];
}

void	fmat4_mul(t_fmat4 m1, t_fmat4 m2, t_fmat4 *dest)
{
	dest->raw[0][0] = m1.raw[0][0] * m2.raw[0][0] + m1.raw[0][1] * m2.raw[1][0]
		+ m1.raw[0][2] * m2.raw[2][0] + m1.raw[0][3] * m2.raw[3][0];
	dest->raw[0][1] = m1.raw[0][0] * m2.raw[0][1] + m1.raw[0][1] * m2.raw[1][1]
		+ m1.raw[0][2] * m2.raw[2][1] + m1.raw[0][3] * m2.raw[3][1];
	dest->raw[0][2] = m1.raw[0][0] * m2.raw[0][2] + m1.raw[0][1] * m2.raw[1][2]
		+ m1.raw[0][2] * m2.raw[2][2] + m1.raw[0][3] * m2.raw[3][2];
	dest->raw[0][3] = m1.raw[0][0] * m2.raw[0][3] + m1.raw[0][1] * m2.raw[1][3]
		+ m1.raw[0][2] * m2.raw[2][3] + m1.raw[0][3] * m2.raw[3][3];
	dest->raw[1][0] = m1.raw[1][0] * m2.raw[0][0] + m1.raw[1][1] * m2.raw[1][0]
		+ m1.raw[1][2] * m2.raw[2][0] + m1.raw[1][3] * m2.raw[3][0];
	dest->raw[1][1] = m1.raw[1][0] * m2.raw[0][1] + m1.raw[1][1] * m2.raw[1][1]
		+ m1.raw[1][2] * m2.raw[2][1] + m1.raw[1][3] * m2.raw[3][1];
	dest->raw[1][2] = m1.raw[1][0] * m2.raw[0][2] + m1.raw[1][1] * m2.raw[1][2]
		+ m1.raw[1][2] * m2.raw[2][2] + m1.raw[1][3] * m2.raw[3][2];
	dest->raw[1][3] = m1.raw[1][0] * m2.raw[0][3] + m1.raw[1][1] * m2.raw[1][3]
		+ m1.raw[1][2] * m2.raw[2][3] + m1.raw[1][3] * m2.raw[3][3];
	dest->raw[2][0] = m1.raw[2][0] * m2.raw[0][0] + m1.raw[2][1] * m2.raw[1][0]
		+ m1.raw[2][2] * m2.raw[2][0] + m1.raw[2][3] * m2.raw[3][0];
	dest->raw[2][1] = m1.raw[2][0] * m2.raw[0][1] + m1.raw[2][1] * m2.raw[1][1]
		+ m1.raw[2][2] * m2.raw[2][1] + m1.raw[2][3] * m2.raw[3][1];
	dest->raw[2][2] = m1.raw[2][0] * m2.raw[0][2] + m1.raw[2][1] * m2.raw[1][2]
		+ m1.raw[2][2] * m2.raw[2][2] + m1.raw[2][3] * m2.raw[3][2];
	dest->raw[2][3] = m1.raw[2][0] * m2.raw[0][3] + m1.raw[2][1] * m2.raw[1][3]
		+ m1.raw[2][2] * m2.raw[2][3] + m1.raw[2][3] * m2.raw[3][3];
	fmat4_mul2(m1, m2, dest);
}
