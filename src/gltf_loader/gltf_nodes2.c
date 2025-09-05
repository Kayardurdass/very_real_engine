/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_nodes2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 16:43:38 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 16:45:22 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	from_json_to_vecn(json_t *json, float *v, size_t n)
{
	size_t	i;
	json_t	*elem;

	if (json_array_size(json) != n)
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	i = -1;
	while (++i < n)
	{
		elem = json_array_get(json, i);
		if (!json_is_number(elem))
			return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
		v[i] = json_number_value(elem);
	}
	return (true);
}

bool	get_transforms(json_t *node_json, t_node *node)
{
	json_t	*rotation;
	json_t	*scale;
	json_t	*translation;

	rotation = json_object_get(node_json, "rotation");
	if (json_is_array(rotation) && !from_json_to_vecn(rotation,
			node->rotation.raw, 4))
		return (false);
	else if (!json_is_array(rotation))
		node->rotation.w = 1.0f;
	scale = json_object_get(node_json, "scale");
	if (json_is_array(scale) && !from_json_to_vecn(scale, node->scale.raw, 3))
		return (false);
	else if (!json_is_array(scale))
		fvec3_fill(&node->scale, 1.0f);
	translation = json_object_get(node_json, "translation");
	if (json_is_array(translation) && !from_json_to_vecn(translation,
			node->translation.raw, 3))
		return (false);
	return (true);
}

bool	get_matrix_transform(json_t *node_json, t_node *node)
{
	int		i;
	int		j;
	json_t	*value;
	json_t	*matrix;
	int		count;

	matrix = json_object_get(node_json, "matrix");
	if (!json_is_array(matrix))
		return (true);
	count = json_array_size(matrix);
	if (count != 16)
		return (ft_error(__FILE__, __LINE__, "node's matrix error\n"), false);
	i = -1;
	while (++i < 4)
	{
		j = -1;
		while (++j < 4)
		{
			value = json_array_get(matrix, (i * 4) + j);
			node->local_transform.raw[i][j] = json_number_value(value);
		}
	}
	return (true);
}
