/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_accessors.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 06:12:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/05 14:33:46 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static t_accessor_type	get_accessor_type(char *type)
{
	if (!ft_strcmp(type, "VEC2"))
		return (VEC2);
	if (!ft_strcmp(type, "VEC3"))
		return (VEC3);
	if (!ft_strcmp(type, "VEC4"))
		return (VEC4);
	if (!ft_strcmp(type, "MAT2"))
		return (MAT2);
	if (!ft_strcmp(type, "MAT3"))
		return (MAT3);
	if (!ft_strcmp(type, "MAT4"))
		return (MAT4);
	if (!ft_strcmp(type, "SCALAR"))
		return (SCALAR);
	return (NO_TYPE);
}

static bool	get_accessor(json_t	*accessor_json, t_accessor *accessor,
			t_helper *helper)
{
	json_t	*buffer_view;
	json_t	*component_type;
	json_t	*count;
	json_t	*type;

	buffer_view = json_object_get(accessor_json, "bufferView");
	if (!json_is_integer(buffer_view))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	component_type = json_object_get(accessor_json, "componentType");
	if (!json_is_integer(component_type))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	count = json_object_get(accessor_json, "count");
	if (!json_is_integer(count))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	type = json_object_get(accessor_json, "type");
	if (!json_is_string(type))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	accessor->type = get_accessor_type((char *)json_string_value(type));
	accessor->component_type = json_integer_value(component_type);
	accessor->buffer_view = json_integer_value(buffer_view);
	if (accessor->buffer_view > helper->buffer_view_count)
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	accessor->count = json_integer_value(count);
	accessor->data = helper->buffer_views[accessor->buffer_view].data;
	return (true);
}

bool	get_accessors(t_helper *helper)
{
	json_t		*accessors;
	json_t		*accessor;
	uint32_t	i;

	accessors = json_object_get(helper->file, "accessors");
	if (!json_is_array(accessors))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	helper->accessor_count = json_array_size(accessors);
	helper->accessors = ft_calloc(helper->accessor_count, sizeof(t_accessor));
	if (!helper->accessors)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	i = -1;
	while (++i < helper->accessor_count)
	{
		accessor = json_array_get(accessors, i);
		if (!get_accessor(accessor, helper->accessors + i, helper))
			return (false);
	}
	return (true);
}
