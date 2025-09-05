/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec4_normalize.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 17:31:59 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/15 17:37:44 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec4_normalize(t_fvec4 *v)
{
	float	norm;

	norm = fvec4_norm(*v);
	v->x /= norm;
	v->y /= norm;
	v->z /= norm;
	v->w /= norm;
}
