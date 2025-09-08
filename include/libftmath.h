/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftmath.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 05:17:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/08 05:04:27 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFTMATH_H
# define LIBFTMATH_H

# include "vec_types.h"
# include <math.h>
# include <stdbool.h>
# include "libft.h"
# include <stdio.h>

# ifndef MAX
#  define MAX(a, b) ((a > b) ? a : b)
# endif
# ifndef MIN
#  define MIN(a, b) ((a < b) ? a : b)
# endif
# ifndef EPSILON
#  define EPSILON 1e-6f
# endif

// SCALAR

float		flerp(float from, float to, float t);
float		fclamp(float a, float min, float max);
bool		fequal(float a, float b, float eps);
void		fswap(float *a, float *b);
float		frad(float r);
float		ffract(float f);
uint32_t	iclamp(uint32_t a, uint32_t min, uint32_t max);

// VEC2

void	to_fvec2(float *v, t_fvec2 *dest);
void	fvec2_copy(t_fvec2 v, t_fvec2 *dest);
void	fvec2_fill(t_fvec2 *v, float s);
float	fvec2_dot(t_fvec2 a, t_fvec2 b);
float	fvec2_cross(t_fvec2 a, t_fvec2 b);
float	fvec2_norm(t_fvec2 v);
void	fvec2_add(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_sub(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_mul(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_div(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_divs(t_fvec2 v, float s, t_fvec2 *dest);
void	fvec2_scale(t_fvec2 v, float s, t_fvec2 *dest);
void	fvec2_normalize(t_fvec2 *v);
void	fvec2_rotate(t_fvec2 v, float angle, t_fvec2 *dest);
void	fvec2_center(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
float	fvec2_distance(t_fvec2 a, t_fvec2 b);
void	fvec2_maxv(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_minv(t_fvec2 a, t_fvec2 b, t_fvec2 *dest);
void	fvec2_clamp(t_fvec2 v, t_fvec2 max, t_fvec2 min, t_fvec2 *dest);
void	fvec2_lerp(t_fvec2 from, t_fvec2 to, float t, t_fvec2 *dest);
void	fvec2_floor(t_fvec2 v, t_fvec2 *dest);
void	fvec2_print(t_fvec2 v);
void	fvec2_fract(t_fvec2 *v);

// VEC3

void	to_fvec3(float *v, t_fvec3 *dest);
void	fvec3_copy(t_fvec3 v, t_fvec3 *dest);
void	fvec3_fill(t_fvec3 *v, float s);
float	fvec3_dot(t_fvec3 a, t_fvec3 b);
void	fvec3_cross(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
float	fvec3_norm(t_fvec3 v);
void	fvec3_add(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_sub(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_mul(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_div(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_divs(t_fvec3 v, float s, t_fvec3 *dest);
void	fvec3_scale(t_fvec3 v, float s, t_fvec3 *dest);
void	fvec3_normalize(t_fvec3 *v);
void	fvec3_rotate(t_fvec3 v, t_quat q, t_fvec3 *dest);
void	fvec3_center(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
float	fvec3_distance(t_fvec3 a, t_fvec3 b);
void	fvec3_maxv(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_minv(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_clamp(t_fvec3 v, t_fvec3 max, t_fvec3 min, t_fvec3 *dest);
void	fvec3_lerp(t_fvec3 from, t_fvec3 to, float t, t_fvec3 *dest);
void	fvec3_floor(t_fvec3 v, t_fvec3 *dest);
float	fvec3_angle(t_fvec3 a, t_fvec3 b);
void	fvec3_proj(t_fvec3 a, t_fvec3 b, t_fvec3 *dest);
void	fvec3_print(t_fvec3 v);
bool	fvec3_eq(t_fvec3 a, t_fvec3 b, float eps);

// VEC4

void	fvec4_fill(t_fvec4 *v, float s);
void	fvec4_print(t_fvec4 v);
float	fvec4_norm(t_fvec4 v);
void	fvec4_normalize(t_fvec4 *v);
float	fvec4_distance(t_fvec4 *a, t_fvec4 *b);

// MAT2

void	to_fmat2(float **m, t_fmat2 *dest);
void	fmat2_copy(t_fmat2 *m, t_fmat2 *dest);
void	fmat2_identity(t_fmat2 *m);
void	fmat2_fill(t_fmat2 *m, float s);
void	fmat2_mulv(t_fmat2 *m, t_fvec2 *v, t_fvec2 *dest);
void	fmat2_scale(t_fmat2 *m, float s, t_fmat2 *dest);
float	fmat2_det(t_fmat2 *m);
float	fmat2_trace(t_fmat2 *m);

// MAT4

void	transform_to_fmat4(t_quat q, t_fvec3 trs, t_fvec3 scle, t_fmat4 *dest);
void	fmat4_make_translation(t_fvec3 translation, t_fmat4 *m);
void	fmat4_make_scale(t_fvec3 scale, t_fmat4 *m);
void	fmat4_make_rotation_quat(t_quat q, t_fmat4 *m);
void	fmat4_mulv(t_fmat4 m, t_fvec4 v, t_fvec4 *dest);
void	fmat4_mul(t_fmat4 m1, t_fmat4 m2, t_fmat4 *dest);
void	fmat4_fill(t_fmat4 *m, float s);
void	fmat4_identity(t_fmat4 *m);
void	fmat4_copy(t_fmat4 *m, t_fmat4 *dest);
void	fmat4_print(t_fmat4 m);
void	fmat4_mulv3(t_fmat4 m, t_fvec3 v, float s, t_fvec3 *dest);
void	fmat4_normalize(t_fmat4 *m);
float	fmat4_trace(t_fmat4 m);
void	fmat4_to_transforms(t_fmat4 m, t_fvec3 *pos, t_fvec3 *scale, t_quat *rotation);

// QUAT

void	quat_to_view(t_fvec3 eye, t_quat q, t_fmat4 *m);
void	quat_to_fmat4(t_quat q, t_fmat4 *m);
void	quat_from_axis_angle(t_fvec3 axis, float angle, t_quat *q);
void	quat_mul(t_quat a, t_quat b, t_quat *dest);
void	quat_rotatev(t_quat q, t_fvec3 v, t_fvec3 *dest);

// OTHER

void	aabb_center(t_aabb aabb, t_fvec3 *p);
void	perspective_fmat4(float aspect, t_fmat4 *m);

#endif
