/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:42:58 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:25:20 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec2_rotate(t_fvec2 v, float angle, t_fvec2 *dest)
{
	float	c;
	float	s;

	c = cosf(angle);
	s = sinf(angle);
	dest->raw[0] = c * v.x - s * v.y;
	dest->raw[1] = s * v.x + c * v.y;
}
