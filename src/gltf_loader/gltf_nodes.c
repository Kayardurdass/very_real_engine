/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_nodes.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 04:58:04 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/18 19:19:32 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	get_childrens(json_t *node_json, t_node *node, t_helper *helper)
{
	json_t	*childrens;
	json_t	*children;
	int		i;
	int		count;

	childrens = json_object_get(node_json, "children");
	if (!json_is_array(childrens))
		return (node->children_count = 0, node->childrens = NULL, true);
	count = json_array_size(childrens);
	node->childrens = (t_node **)ft_calloc(count, sizeof(t_node *));
	node->children_count = count;
	i = -1;
	while (++i < count)
	{
		children = json_array_get(childrens, i);
		if (json_integer_value(children) >= helper->node_count)
			return (ft_error(__FILE__, __LINE__, "childrn wrng val\n"), false);
		node->childrens[i] = &helper->nodes[json_integer_value(children)];
	}
	return (true);
}

static bool	get_node(json_t *node_json, t_node *node, t_helper *helper)
{
	json_t	*name;
	json_t	*mesh;

	name = json_object_get(node_json, "name");
	if (!json_is_string(name))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	mesh = json_object_get(node_json, "mesh");
	if (json_object_get(node_json, "matrix"))
	{
		if (!get_matrix_transform(node_json, node))
			return (false);
		fmat4_to_transforms(node->local_transform, &node->translation,
			&node->scale, &node->rotation);
	}
	else
	{
		get_transforms(node_json, node);
		transform_to_fmat4(node->rotation, node->translation, node->scale,
			&node->local_transform);
	}
	node->name = ft_strdup(json_string_value(name));
	get_childrens(node_json, node, helper);
	if (!json_is_integer(mesh))
		return (node->mesh = NULL, true);
	return (node->mesh = &helper->meshes[json_integer_value(mesh)], true);
}

bool	get_nodes(t_helper *helper)
{
	json_t		*nodes;
	json_t		*node;
	uint32_t	i;

	nodes = json_object_get(helper->file, "nodes");
	if (!json_is_array(nodes))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	i = -1;
	helper->nodes = ft_calloc(json_array_size(nodes), sizeof(t_node));
	if (!helper->nodes)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	helper->node_count = json_array_size(nodes);
	while (++i < helper->node_count)
	{
		node = json_array_get(nodes, i);
		if (!get_node(node, &helper->nodes[i], helper))
			return (false);
	}
	return (true);
}
