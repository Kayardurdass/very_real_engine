/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_lerp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 17:44:11 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/13 17:52:47 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fvec2_lerp(t_fvec2 from, t_fvec2 to, float t, t_fvec2 *dest)
{
	dest->raw[0] = flerp(from.x, to.x, t);
	dest->raw[1] = flerp(from.y, to.y, t);
}
