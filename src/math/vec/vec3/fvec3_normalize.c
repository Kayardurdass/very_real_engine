/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_normalize.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:37:24 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/11 21:12:59 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_normalize(t_fvec3 *v)
{
	float	norm;

	norm = fvec3_norm(*v) + EPSILON;
	fvec3_divs(*v, norm, v);
}
