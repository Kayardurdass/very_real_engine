/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_primitives.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 16:54:20 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 17:25:04 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	get_material(json_t *primitive_json, int32_t *material)
{
	json_t	*mat;

	mat = json_object_get(primitive_json, "material");
	if (json_is_integer(mat))
		*material = json_integer_value(mat);
	else
		*material = -1;
	return (true);
}

static bool	get_primitive(json_t *prim, t_accessor acc[4], t_helper *helper)
{
	json_t	*attributes;
	json_t	*pos;
	json_t	*norm;
	json_t	*tex_coord;
	json_t	*indices;

	attributes = json_object_get(prim, "attributes");
	if (!json_is_object(attributes))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	pos = json_object_get(attributes, "POSITION");
	if (!json_is_integer(pos))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	norm = json_object_get(attributes, "NORMAL");
	if (!json_is_integer(norm))
		ft_error(__FILE__, __LINE__, "no normal data");
	tex_coord = json_object_get(attributes, "TEXCOORD_0");
	if (!json_is_integer(tex_coord))
		ft_error(__FILE__, __LINE__, "no uv data");
	indices = json_object_get(prim, "indices");
	if (!json_is_integer(indices))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	return (acc[0] = helper->accessors[json_integer_value(pos)],
		acc[1] = helper->accessors[json_integer_value(norm)],
		acc[2] = helper->accessors[json_integer_value(tex_coord)],
		acc[3] = helper->accessors[json_integer_value(indices)], true);
}

static bool	check_accessors(t_accessor acc[4], int32_t *mat, t_helper *helper)
{
	if (acc[0].count != acc[1].count || acc[1].count != acc[2].count
		|| acc[2].count != acc[0].count)
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	if (acc[0].type == VEC3 && acc[0].component_type == FLOAT && acc[1].type
		== VEC3 && acc[1].component_type == FLOAT && acc[2].type == VEC3
		&& acc[2].component_type == FLOAT && acc[0].type == SCALAR
		&& acc[0].component_type == UNSIGNED_SHORT)
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	if (*mat != -1 && (uint32_t) * mat >= helper->material_count)
		return (ft_error(__FILE__, __LINE__, "invalid mesh's mat"), false);
	else if (*mat == -1)
		*mat = 0;
	else
		*mat = helper->textures[helper->materials[*mat].texture];
	return (true);
}

bool	get_mesh_primitive(json_t *prim, t_accessor acc[4],
											int32_t *mat, t_helper *helper)
{
	get_primitive(prim, acc, helper);
	get_material(prim, mat);
	return (check_accessors(acc, mat, helper));
}
