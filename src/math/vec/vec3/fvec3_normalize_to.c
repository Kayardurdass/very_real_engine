/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_normalize_to.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:40:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:30:07 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec3_normalize_to(t_fvec3 v, t_fvec3 *dest)
{
	float	norm;

	norm = fvec3_norm(v);
	fvec3_divs(v, norm, dest);
}
