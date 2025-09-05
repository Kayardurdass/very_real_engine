/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_mulv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 23:05:34 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/15 15:39:02 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat4_mulv(t_fmat4 m, t_fvec4 v, t_fvec4 *dest)
{
	dest->raw[0] = m.raw[0][0] * v.raw[0] + m.raw[0][1] * v.raw[1]
		+ m.raw[0][2] * v.raw[2] + m.raw[0][3] * v.raw[3];
	dest->raw[1] = m.raw[1][0] * v.raw[0] + m.raw[1][1] * v.raw[1]
		+ m.raw[1][2] * v.raw[2] + m.raw[1][3] * v.raw[3];
	dest->raw[2] = m.raw[2][0] * v.raw[0] + m.raw[2][1] * v.raw[1]
		+ m.raw[2][2] * v.raw[2] + m.raw[2][3] * v.raw[3];
	dest->raw[3] = m.raw[3][0] * v.raw[0] + m.raw[3][1] * v.raw[1]
		+ m.raw[3][2] * v.raw[2] + m.raw[3][3] * v.raw[3];
}
