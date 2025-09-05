/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 01:50:48 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:35:14 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

char	*get_dir_path(const char *path)
{
	char	*ret;
	char	*a;

	a = ft_strrchr(path, '/');
	if (!a)
		return (ft_strdup("./"));
	ret = ft_strdup(path);
	if (!ret)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), NULL);
	*(ft_strrchr(ret, '/') + 1) = 0;
	return (ret);
}

void	add_to_tab(uint16_t *tab, uint16_t a, uint32_t size)
{
	uint32_t	i;

	i = -1;
	if (!tab)
		return ;
	while (++i < size)
		tab[i] += a;
}

void	print_mesh_info(t_mesh *mesh)
{
	uint32_t	i;
	t_fvec3		pos;
	t_fvec3		norm;
	t_fvec2		uv;

	printf("VERTICES: \n");
	i = -1;
	while (++i < mesh->vertex_count)
	{
		pos = mesh->vertices.positions[i];
		norm = mesh->vertices.normals[i];
		uv = mesh->vertices.uvs[i];
		printf("v %d: %f %f %f, %f %f %f, %f %f, %d\n", i, pos.x, pos.y,
			pos.z, norm.x, norm.y, norm.z, uv.x,
			uv.y, mesh->vertices.samplers[i]);
	}
	printf("INDICES: \n");
	i = 0;
	while (i < mesh->index_count)
	{
		printf("%d %d %d\n", (uint32_t)mesh->indices[i],
			(uint32_t)mesh->indices[i + 1],
			(uint32_t)mesh->indices[i + 2]);
		i += 3;
	}
}

void	print_scene_info(t_scene *scene)
{
	uint32_t	i;

	i = -1;
	printf("Node count: %d\n", scene->node_count);
	while (++i < scene->mesh_count)
	{
		fmat4_print(scene->nodes[i].local_transform);
		print_mesh_info(&scene->meshes[i]);
	}
}
