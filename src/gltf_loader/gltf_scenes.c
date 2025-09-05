/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_scenes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 04:02:44 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 01:36:50 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static void	update_node_transform(t_node *node, t_fmat4 parent_transform)
{
	uint32_t	i;

	fmat4_mul(node->local_transform, parent_transform, &node->global_transform);
	i = -1;
	while (++i < node->children_count)
		update_node_transform(node->childrens[i], node->global_transform);
}

static void	update_scene_transforms(t_scene *scene)
{
	uint32_t	i;
	t_fmat4		m;

	i = -1;
	fmat4_identity(&m);
	while (++i < scene->children_count)
		update_node_transform(scene->childrens[i], m);
}

static bool	get_scene(json_t *scene_json, t_scene *scene, t_helper *helper)
{
	json_t		*name;
	json_t		*nodes;
	json_t		*node;

	name = json_object_get(scene_json, "name");
	if (!json_is_string(name))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	nodes = json_object_get(scene_json, "nodes");
	if (!json_is_array(nodes))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	scene->childrens = ft_calloc(json_array_size(nodes), sizeof(t_node));
	if (!scene->childrens)
		return (ft_error(__FILE__, __LINE__, "malloc error"), false);
	scene->children_count = 0;
	while (scene->children_count < json_array_size(nodes))
	{
		node = json_array_get(nodes, scene->children_count);
		if (!json_is_integer(node))
			return (ft_error(__FILE__, __LINE__, "gltf parsing er"), false);
		scene->childrens[scene->children_count++]
			= &helper->nodes[json_integer_value(node)];
	}
	update_scene_transforms(scene);
	return (scene->name = ft_strdup((char *)json_string_value(name)), true);
}

bool	get_scenes(t_helper *helper)
{
	json_t		*scenes;
	json_t		*scene;

	scenes = json_object_get(helper->file, "scenes");
	if (!json_is_array(scenes))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error:\
			no scenes object or not an array"), false);
	helper->scene_count = json_array_size(scenes);
	scene = json_array_get(scenes, 0);
	helper->scene.nodes = helper->nodes;
	helper->scene.node_count = helper->node_count;
	helper->scene.meshes = helper->meshes;
	helper->scene.mesh_count = helper->mesh_count;
	helper->scene.textures = helper->images;
	helper->scene.texture_count = helper->texture_count;
	if (!get_scene(scene, &helper->scene, helper))
		return (false);
	return (true);
}
