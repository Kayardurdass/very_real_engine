/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_clamp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 16:57:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:21:54 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec2_clamp(t_fvec2 v, t_fvec2 min, t_fvec2 max, t_fvec2 *dest)
{
	dest->raw[0] = fclamp(v.x, min.x, max.x);
	dest->raw[1] = fclamp(v.y, min.y, max.y);
}
