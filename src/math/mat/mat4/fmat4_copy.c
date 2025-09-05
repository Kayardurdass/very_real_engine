/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fmat4_copy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 22:46:14 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/18 22:52:05 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftmath.h"

void	fmat4_copy(t_fmat4 *m, t_fmat4 *dest)
{
	dest->raw[0][0] = m->raw[0][0];
	dest->raw[0][1] = m->raw[0][1];
	dest->raw[0][2] = m->raw[0][2];
	dest->raw[0][3] = m->raw[0][3];
	dest->raw[1][0] = m->raw[1][0];
	dest->raw[1][1] = m->raw[1][1];
	dest->raw[1][2] = m->raw[1][2];
	dest->raw[1][3] = m->raw[1][3];
	dest->raw[2][0] = m->raw[2][0];
	dest->raw[2][1] = m->raw[2][1];
	dest->raw[2][2] = m->raw[2][2];
	dest->raw[2][3] = m->raw[2][3];
	dest->raw[3][0] = m->raw[3][0];
	dest->raw[3][1] = m->raw[3][1];
	dest->raw[3][2] = m->raw[3][2];
	dest->raw[2][3] = m->raw[3][3];
}
