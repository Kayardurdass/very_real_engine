/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_types.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 15:20:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/07 11:15:52 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VEC_TYPES_H
# define VEC_TYPES_H

# include <stdint.h>

typedef union	u_fvec2
{
	float	raw[2];
	struct
	{
		float	x;
		float	y;
	};
}	t_fvec2;

typedef union	u_fvec3
{
	float	raw[3];
	struct
	{
		float	x;
		float	y;
		float	z;
	};
}	t_fvec3;

typedef union	u_fvec4
{
	float	raw[4];
	struct
	{
		float	x;
		float	y;
		float	z;
		float	w;
	};
}	t_fvec4;

typedef union	u_i8vec2
{
	int8_t	raw[2];
	struct
	{
		int8_t	x;
		int8_t	y;
	};
}	t_i8vec2;

typedef union	u_i8vec3
{
	int8_t	raw[3];
	struct
	{
		int8_t	x;
		int8_t	y;
		int8_t	z;
	};
}	t_i8vec3;

typedef union	u_i8vec4
{
	int8_t	raw[4];
	struct
	{
		int8_t	x;
		int8_t	y;
		int8_t	z;
		int8_t	w;
	};
}	t_i8vec4;

typedef union	u_i16vec2
{
	int16_t	raw[2];
	struct
	{
		int16_t	x;
		int16_t	y;
	};
}	t_i16vec2;

typedef union	u_i16vec3
{
	int16_t	raw[3];
	struct
	{
		int16_t	x;
		int16_t	y;
		int16_t	z;
	};
}	t_i16vec3;

typedef union	u_i16vec4
{
	int16_t	raw[4];
	struct
	{
		int16_t	x;
		int16_t	y;
		int16_t	z;
		int16_t	w;
	};
}	t_i16vec4;

typedef union	u_i32vec2
{
	int32_t	raw[2];
	struct
	{
		int32_t	x;
		int32_t	y;
	};
}	t_i32vec2;

typedef union	u_i32vec3
{
	int32_t	raw[3];
	struct
	{
		int32_t	x;
		int32_t	y;
		int32_t	z;
	};
}	t_i32vec3;

typedef union	u_i32vec4
{
	int32_t	raw[4];
	struct
	{
		int32_t	x;
		int32_t	y;
		int32_t	z;
		int32_t	w;
	};
}	t_i32vec4;

typedef union	u_i64vec2
{
	int64_t	raw[2];
	struct
	{
		int64_t	x;
		int64_t	y;
	};
}	t_i64vec2;

typedef union	u_i64vec3
{
	int64_t	raw[3];
	struct
	{
		int64_t	x;
		int64_t	y;
		int64_t	z;
	};
}	t_i64vec3;

typedef union	u_i64vec4
{
	int64_t	raw[4];
	struct
	{
		int64_t	x;
		int64_t	y;
		int64_t	z;
		int64_t	w;
	};
}	t_i64vec4;

typedef union	u_ui8vec2
{
	uint8_t	raw[2];
	struct
	{
		uint8_t	x;
		uint8_t	y;
	};
}	t_ui8vec2;

typedef union	u_ui8vec3
{
	uint8_t	raw[3];
	struct
	{
		uint8_t	x;
		uint8_t	y;
		uint8_t	z;
	};
}	t_ui8vec3;

typedef union	u_ui8vec4
{
	uint8_t	raw[4];
	struct
	{
		uint8_t	x;
		uint8_t	y;
		uint8_t	z;
		uint8_t	w;
	};
}	t_ui8vec4;

typedef union	u_ui16vec2
{
	uint16_t	raw[2];
	struct
	{
		uint16_t	x;
		uint16_t	y;
	};
}	t_ui16vec2;

typedef union	u_ui16vec3
{
	uint16_t	raw[3];
	struct
	{
		uint16_t	x;
		uint16_t	y;
		uint16_t	z;
	};
}	t_ui16vec3;

typedef union	u_ui16vec4
{
	uint16_t	raw[4];
	struct
	{
		uint16_t	x;
		uint16_t	y;
		uint16_t	z;
		uint16_t	w;
	};
}	t_ui16vec4;

typedef union	u_ui32vec2
{
	uint32_t	raw[2];
	struct
	{
		uint32_t	x;
		uint32_t	y;
	};
}	t_ui32vec2;

typedef union	u_ui32vec3
{
	uint32_t	raw[3];
	struct
	{
		uint32_t	x;
		uint32_t	y;
		uint32_t	z;
	};
}	t_ui32vec3;

typedef union	u_ui32vec4
{
	uint32_t	raw[4];
	struct
	{
		uint32_t	x;
		uint32_t	y;
		uint32_t	z;
		uint32_t	w;
	};
}	t_ui32vec4;

typedef union	u_ui64vec2
{
	uint64_t	raw[2];
	struct
	{
		uint64_t	x;
		uint64_t	y;
	};
}	t_ui64vec2;

typedef union	u_ui64vec3
{
	uint64_t	raw[3];
	struct
	{
		uint64_t	x;
		uint64_t	y;
		uint64_t	z;
	};
}	t_ui64vec3;

typedef union	u_ui64vec4
{
	uint64_t	raw[4];
	struct
	{
		uint64_t	x;
		uint64_t	y;
	};
}	t_ui64vec4;

typedef union	u_fmat2
{
	float	raw[2][2];
	struct
	{
		float	m00;
		float	m01;
		float	m10;
		float	m11;
	};
}	t_fmat2;

typedef union	u_fmat3
{
	float	raw[3][3];
	struct
	{
		float	m00;
		float	m01;
		float	m02;
		float	m10;
		float	m11;
		float	m12;
		float	m20;
		float	m21;
		float	m22;
	};
}	t_fmat3;

typedef union	u_fmat4
{
	float	raw[4][4];
	struct
	{
		float	m00;
		float	m01;
		float	m02;
		float	m03;
		float	m10;
		float	m11;
		float	m12;
		float	m13;
		float	m20;
		float	m21;
		float	m22;
		float	m23;
		float	m30;
		float	m31;
		float	m32;
		float	m33;
	};
}	t_fmat4;

typedef union	u_quat
{
	float	raw[4];
	struct
	{
		float	x;
		float	y;
		float	z;
		float	w;
	};
}	t_quat;

typedef union	u_ray
{
	float	raw[2][3];
	struct
	{
		t_fvec3	origin;
		t_fvec3	direction;
	};
}	t_ray;

typedef union u_aabb
{
	float	raw[8];
	struct
	{
		float	min_x;
		float	max_x;
		float	min_y;
		float	max_y;
		float	min_z;
		float	max_z;
		float	min_w;
		float	max_w;
	};
}	t_aabb;

#endif
