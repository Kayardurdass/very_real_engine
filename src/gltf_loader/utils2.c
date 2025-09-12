/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 16:34:45 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 14:46:49 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

void	free_helper(t_helper *helper)
{
	uint32_t	i;

	i = -1;
	while (++i < helper->buffer_count)
		free(helper->buffers[i].data);
	free(helper->buffers);
	free(helper->accessors);
	free(helper->buffer_views);
	free(helper->path);
	free(helper->dir_path);
	free(helper->materials);
	json_delete(helper->file);
}

void	free_helper_full(t_helper *helper)
{
	uint32_t	i;

	i = -1;
	while (++i < helper->buffer_count)
		free(helper->buffers[i].data);
	i = -1;
	while (++i < helper->mesh_count)
	{
		free(helper->meshes[i].vertices.normals);
		free(helper->meshes[i].vertices.positions);
		free(helper->meshes[i].vertices.samplers);
		free(helper->meshes[i].vertices.uvs);
		free(helper->meshes[i].indices);
	}
	free(helper->meshes);
	free(helper->buffers);
	free(helper->accessors);
	free(helper->buffer_views);
	free(helper->path);
	free(helper->dir_path);
	free(helper->nodes);
	free(helper->scene.childrens);
	free(helper->materials);
	json_delete(helper->file);
}
