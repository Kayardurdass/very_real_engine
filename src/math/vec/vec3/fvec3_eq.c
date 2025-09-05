/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fvec3_eq.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:10:13 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/19 21:28:37 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

bool	fvec3_eq(t_fvec3 a, t_fvec3 b, float eps)
{
	return (fequal(a.x, b.x, eps) && fequal(a.y, b.y, eps)
		&& fequal(a.z, b.z, eps));
}
