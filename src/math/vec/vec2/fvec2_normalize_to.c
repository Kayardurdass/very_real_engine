/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_normalize_to.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:40:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:25:06 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec2_normalize_to(t_fvec2 v, t_fvec2 *dest)
{
	float	norm;

	norm = fvec2_norm(v);
	fvec2_divs(v, norm, dest);
}
