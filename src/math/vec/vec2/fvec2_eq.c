/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec2_eq.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:10:13 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:23:09 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

bool	fvec2_eq(t_fvec2 a, t_fvec2 b, float eps)
{
	return (fequal(a.x, b.x, eps) && fequal(a.y, b.y, eps));
}
