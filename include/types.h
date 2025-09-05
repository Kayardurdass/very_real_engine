/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 01:29:38 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/11 20:02:23 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include "vec_types.h"
# include <stdbool.h>

typedef struct s_vertex
{
	t_fvec3	pos;
	t_fvec3	normal;
	t_fvec2	tex_coord;
}	t_vertex;

typedef struct s_vertices
{
	t_fvec3		*positions;
	t_fvec3		*normals;
	t_fvec2		*uvs;
	uint32_t	*samplers;
}	t_vertices;

typedef struct s_mesh
{
	t_vertices	vertices;
	t_vertices	transformed_vertices;
	uint32_t	vertex_count;
	uint32_t	*indices;
	uint32_t	index_count;
	char		*name;
}	t_mesh;


# if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__

typedef union u_color
{
    uint32_t    raw;
    struct
    {
        uint8_t    b;
        uint8_t    g;
        uint8_t    r;
        uint8_t    a;
    };
}    t_color;

# else

typedef union u_color
{
    uint32_t    raw;
    struct
    {
        uint8_t    a;
        uint8_t    r;
        uint8_t    g;
        uint8_t    b;
    };
}    t_color;

# endif

typedef struct	s_image
{
	void	*ptr;
	t_color	*data;
	int32_t	width;
	int32_t	height;
	int32_t	bpp;
	int32_t	line;
	int32_t	endian;
}	t_image;

typedef struct s_node
{
	const char		*name;
	t_mesh			*mesh;
	struct s_node	**childrens;
	uint32_t		children_count;
	t_quat			rotation;
	t_fvec3			scale;
	t_fvec3			translation;
	t_fmat4			local_transform;
	t_fmat4			global_transform;
	t_aabb			aabb;
	t_aabb			transformed_aabb;
	bool			is_rendered;
}	t_node;

typedef struct s_scene
{
	char		*name;
	t_node		**childrens;
	t_mesh		*meshes;
	t_node		*nodes;
	uint32_t	children_count;
	uint32_t	mesh_count;
	uint32_t	node_count;
	t_image		*textures;
	uint32_t	texture_count;
}	t_scene;

typedef struct	s_camera
{
	t_fmat4	view;
	t_fmat4	perspective;
	t_quat	rotation;
	t_fvec3	pos;
	float	zoom;
	float	far;
	float	near;
	float	fov;
	float	aspect_ratio;
	float	pitch;
	float	yaw;
}	t_camera;

typedef struct	s_input_state
{
	bool	a;
	bool	s;
	bool	d;
	bool	w;
}	t_input_state;

typedef struct	s_player
{
	t_input_state	input_state;
	t_aabb			col_box;
	t_fvec3			pos;
	t_fvec3			next_pos;
	t_fvec3			acceleration;
	t_fvec3			velocity;
	t_ray			ray;
	t_camera		camera;
	bool			is_grounded;
}	t_player;

typedef struct	s_hit_point
{
	t_fvec3		hit_pos;
	t_node		*hit_node;
	uint32_t	tri_index;
	float		t;
}	t_hit_point;

#endif
