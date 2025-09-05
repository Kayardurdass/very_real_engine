/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_clamp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:57:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:27:16 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_clamp(t_fvec3 v, t_fvec3 min, t_fvec3 max, t_fvec3 *dest)
{
	dest->raw[0] = fclamp(v.x, min.x, max.x);
	dest->raw[1] = fclamp(v.y, min.y, max.y);
	dest->raw[2] = fclamp(v.z, min.z, max.z);
}
