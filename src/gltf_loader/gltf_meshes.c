/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_meshes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 07:06:14 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:47:24 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	get_indices(t_accessor a, t_mesh *m)
{
	uint32_t	i;

	m->indices = ft_realloc(m->indices, m->index_count, a.count
			+ m->index_count, sizeof(uint32_t));
	if (!m->indices)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	if (a.component_type == UNSIGNED_SHORT)
	{
		i = -1;
		while (++i < a.count)
			m->indices[i + m->index_count]
				= (uint32_t) *((uint16_t *)a.data + i) + m->vertex_count;
	}
	else if (a.component_type == UNSIGNED_INT)
	{
		i = -1;
		while (++i < a.count)
			m->indices[i + m->index_count]
				= (uint32_t) *((uint32_t *)a.data + i) + m->vertex_count;
	}
	else
		return (ft_error(__FILE__, __LINE__, "ind incor comp type\n"), false);
	return (m->index_count += a.count, true);
}

static bool	get_vertices(t_accessor acc[4], int32_t mat, t_mesh *m)
{
	m->vertices.positions = ft_realloc(m->vertices.positions,
			m->vertex_count, acc[0].count + m->vertex_count, sizeof(t_fvec3));
	m->vertices.normals = ft_realloc(m->vertices.normals,
			m->vertex_count, acc[1].count + m->vertex_count, sizeof(t_fvec3));
	m->vertices.uvs = ft_realloc(m->vertices.uvs, m->vertex_count,
			acc[2].count + m->vertex_count, sizeof(t_fvec2));
	m->vertices.samplers = ft_realloc(m->vertices.samplers, m->vertex_count,
			acc[2].count + m->vertex_count, sizeof(uint32_t));
	if (!m->vertices.normals || !m->vertices.uvs
		|| !m->vertices.positions || !m->vertices.samplers)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	ft_memcpy(m->vertices.positions + m->vertex_count, acc[0].data,
		acc[0].count * 3 * sizeof(float));
	ft_memcpy(m->vertices.normals + m->vertex_count, acc[1].data,
		acc[1].count * 3 * sizeof(float));
	ft_memcpy(m->vertices.uvs + m->vertex_count, acc[2].data,
		acc[2].count * 2 * sizeof(float));
	ft_memset32(m->vertices.samplers + m->vertex_count, mat, acc[2].count);
	if (!get_indices(acc[3], m))
		return (false);
	return (m->vertex_count += acc[0].count, true);
}

static bool	get_mesh(json_t *mesh_json, t_mesh *mesh, t_helper *helper)
{
	json_t		*name;
	json_t		*primitives;
	t_accessor	acc[4];
	int32_t		material;
	uint32_t	i;

	name = json_object_get(mesh_json, "name");
	if (!json_is_string(name))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	primitives = json_object_get(mesh_json, "primitives");
	if (!json_is_array(primitives))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	i = -1;
	while (++i < json_array_size(primitives))
	{
		if (!get_mesh_primitive(json_array_get(primitives, i), acc,
				&material, helper) || !get_vertices(acc, material, mesh))
			return (false);
	}
	return (true);
}

bool	get_meshes(t_helper *helper)
{
	json_t		*meshes;
	json_t		*mesh;
	uint32_t	i;

	meshes = json_object_get(helper->file, "meshes");
	if (!json_is_array(meshes))
		return (ft_error(__FILE__, __LINE__, "glt parsing error"), false);
	helper->meshes = ft_calloc(json_array_size(meshes), sizeof(t_mesh));
	if (!helper->meshes)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	helper->mesh_count = json_array_size(meshes);
	i = -1;
	while (++i < helper->mesh_count)
	{
		mesh = json_array_get(meshes, i);
		if (!get_mesh(mesh, &helper->meshes[i], helper))
			return (false);
		helper->meshes[i].transformed_vertices.positions = ft_calloc(helper->meshes[i].vertex_count, sizeof(t_fvec3));
	}
	return (true);
}
