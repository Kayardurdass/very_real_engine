/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quat_mul.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 18:41:35 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/23 18:42:33 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	quat_mul(t_quat a, t_quat b, t_quat *dest)
{
	dest->w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
	dest->x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
	dest->y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
	dest->z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
}
