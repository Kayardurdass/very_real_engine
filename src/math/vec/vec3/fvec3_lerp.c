/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_lerp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 17:44:11 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/09 18:57:22 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_lerp(t_fvec3 from, t_fvec3 to, float t, t_fvec3 *dest)
{
	dest->x = flerp(from.x, to.x, t);
	dest->y = flerp(from.y, to.y, t);
	dest->z = flerp(from.z, to.z, t);
}
