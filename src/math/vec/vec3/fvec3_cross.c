/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_cross.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:17:52 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:49:30 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_cross(t_fvec3 a, t_fvec3 b, t_fvec3 *dest)
{
    dest->x = (a.y * b.z) - (a.z * b.y);
    dest->y = (a.z * b.x) - (a.x * b.z);
    dest->z = (a.x * b.y) - (a.y * b.x);
}
