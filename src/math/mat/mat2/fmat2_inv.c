/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat2_inv.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 20:51:39 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/14 00:15:01 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat2_inv(t_fmat2 *m, t_fmat2 *dest)
{
	float	det;

	det = fmat2_det(m);
	if (!det)
		return ;
	dest->raw[0][1] = -m->m01;
	dest->raw[1][0] = -m->m10;
	dest->raw[0][0] = m->m11;
	dest->raw[1][1] = m->m00;
	fmat2_scale(dest, det, dest);
}
