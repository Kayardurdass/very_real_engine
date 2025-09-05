/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_maxv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:52:54 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:29:06 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_maxv(t_fvec3 a, t_fvec3 b, t_fvec3 *dest)
{
	dest->raw[0] = MAX(a.x, b.x);
	dest->raw[1] = MAX(a.y, b.y);
	dest->raw[2] = MAX(a.z, b.z);
}
