/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clamp.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 17:42:16 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:04:02 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

float	fclamp(float a, float min, float max)
{
	if (a < min)
		return (min);
	if (a > max)
		return (max);
	return (a);
}

uint32_t	iclamp(uint32_t a, uint32_t min, uint32_t max)
{
	if (a < min)
		return (min);
	if (a > max)
		return (max);
	return (a);
}

