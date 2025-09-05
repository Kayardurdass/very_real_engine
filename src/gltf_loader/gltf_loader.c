/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_loader.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 01:04:28 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:46:03 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader.h"
#include "gltf_loader_internal.h"

bool	import_gltf_from_path(const char *path, t_scene *scene)
{
	t_helper		helper;
	json_t			*file_json;
	json_error_t	err;

	helper = (t_helper){0};
	file_json = json_load_file(path, O_RDONLY, &err);
	if (!file_json)
		return (ft_error(__FILE__, __LINE__, "Failed to parse json"), false);
	helper.file = file_json;
	helper.path = ft_strdup(path);
	if (!helper.path)
		return (ft_error(__FILE__, __LINE__, "Malloc error"),
			free_helper_full(&helper), false);
	helper.dir_path = get_dir_path(path);
	if (!helper.dir_path)
		return (free_helper_full(&helper), false);
	if (!get_buffers(&helper) || !get_buffer_views(&helper)
		|| !get_accessors(&helper) || !get_materials(&helper)
		|| !get_meshes(&helper) || !get_nodes(&helper) || !get_scenes(&helper))
		return (free_helper_full(&helper), false);
	free_helper(&helper);
	*scene = helper.scene;
	return (true);
}
