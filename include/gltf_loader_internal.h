/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_loader_internal.h                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 01:54:55 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 14:44:55 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLTF_LOADER_INTERNAL_H
# define GLTF_LOADER_INTERNAL_H

# include "jansson.h"
# include "libft.h"
# include "libftmath.h"
# include "types.h"
# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include "utils.h"

typedef enum e_accessor_component_type
{
	SIGNED_BYTE = 5120,
	UNSIGNED_BYTE = 5121,
	SIGNED_SHORT = 5122,
	UNSIGNED_SHORT = 5123,
	UNSIGNED_INT = 5125,
	FLOAT = 5126,
}	t_accessor_component_type;

typedef enum e_accessor_type
{
	SCALAR,
	VEC2,
	VEC3,
	VEC4,
	MAT2,
	MAT3,
	MAT4,
	NO_TYPE,
}	t_accessor_type;

typedef struct s_accessor
{
	uint32_t					buffer_view;
	uint32_t					count;
	t_accessor_component_type	component_type;
	t_accessor_type				type;
	void						*data;
}	t_accessor;

typedef struct s_buffer_view
{
	uint32_t	buffer;
	uint32_t	byte_length;
	uint32_t	byte_offset;
	void		*data;
}	t_buffer_view;

typedef struct s_buffer
{
	uint32_t	byte_length;
	const char	*path;
	void		*data;
}	t_buffer;

typedef struct s_material
{
	char		*name;
	uint32_t	texture;
}	t_material;

typedef struct	s_import_helper
{
	char			*path;
	char			*dir_path;
	json_t			*file;
	t_node			*nodes;
	t_mesh			*meshes;
	t_scene			scene;
	t_buffer_view	*buffer_views;
	t_buffer		*buffers;
	t_accessor		*accessors;
	uint32_t		mesh_count;
	uint32_t		node_count;
	uint32_t		scene_count;
	uint32_t		buffer_count;
	uint32_t		buffer_view_count;
	uint32_t		accessor_count;
	t_image			*images;
	uint32_t		image_count;
	uint32_t		*textures;
	uint32_t		texture_count;
	t_material		*materials;
	uint32_t		material_count;
}	t_helper;

// utils.c
void	free_helper_full(t_helper *helper);
char	*get_dir_path(const char *path);
void	add_to_tab(uint16_t *tab, uint16_t a, uint32_t size);
void	free_helper(t_helper *helper);

// gltf_scenes.c
bool	get_scenes(t_helper *helper);

// gltf_nodes.c
bool	get_nodes(t_helper *helper);
bool	get_transforms(json_t *node_json, t_node *node);
bool	get_matrix_transform(json_t *node_json, t_node *node);

// gltf_buffers.c
bool	get_buffer_views(t_helper *helper);
bool	get_buffers(t_helper *helper);

// gltf_accessors.c
bool	get_accessors(t_helper *helper);

// gltf_meshes.c
bool	get_meshes(t_helper *helper);
bool	get_mesh_primitive(json_t *primitive_json, t_accessor acc[4],
			int32_t *mat, t_helper *helper);

// gltf_materials.
bool	get_materials(t_helper *helper);
#endif
