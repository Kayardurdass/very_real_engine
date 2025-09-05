/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_floor.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:19:05 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:28:50 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_floor(t_fvec3 v, t_fvec3 *dest)
{
	dest->raw[0] = floorf(v.x);
	dest->raw[1] = floorf(v.y);
	dest->raw[2] = floorf(v.z);
}
