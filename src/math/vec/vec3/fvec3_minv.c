/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_minv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:56:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:29:23 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_minv(t_fvec3 a, t_fvec3 b, t_fvec3 *dest)
{
	dest->raw[0] = MIN(a.x, b.x);
	dest->raw[1] = MIN(a.y, b.y);
	dest->raw[2] = MIN(a.z, b.z);
}
