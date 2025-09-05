/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_proj.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:55:16 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 14:29:17 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_proj(t_fvec3 a, t_fvec3 b, t_fvec3 *dest)
{
	fvec3_scale(b, fvec3_dot(a, b) / (fvec3_dot(b, b) + EPSILON), dest);
}
