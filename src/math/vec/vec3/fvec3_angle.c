/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_angle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:26:58 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:26:52 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

float	fvec3_angle(t_fvec3 a, t_fvec3 b)
{
	return (acosf((a.x * b.x + a.y * b.y + a.z * b.z) / (fvec3_norm(a)
				* fvec3_norm(b))));
}
