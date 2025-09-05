/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_normalize.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:37:24 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:24:59 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec2_normalize(t_fvec2 *v)
{
	float	norm;

	norm = fvec2_norm(*v);
	fvec2_divs(*v, norm, v);
}
