/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_buffers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 05:35:37 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/26 16:52:09 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	get_buffer_data(t_buffer *buffer, t_helper *helper)
{
	char	*tmp;
	int		fd;

	tmp = ft_strjoin(helper->dir_path, buffer->path);
	if (!tmp)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	fd = open(tmp, O_RDONLY);
	if (fd == -1)
		return (ft_error(__FILE__, __LINE__, "failed to open %s", tmp),
			free(tmp), false);
	buffer->data = malloc(buffer->byte_length);
	if (!buffer->data)
		return (ft_error(__FILE__, __LINE__, "maoc fail"), free(tmp), false);
	if (read(fd, buffer->data, buffer->byte_length) != buffer->byte_length)
		return (ft_error(__FILE__, __LINE__, "read fail"), free(tmp), false);
	free(tmp);
	close(fd);
	return (true);
}

static bool	get_buffer(json_t *buffer_json, t_buffer *buffer, t_helper *helper)
{
	json_t	*byte_length;
	json_t	*path;

	byte_length = json_object_get(buffer_json, "byteLength");
	if (!json_is_integer(byte_length))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	path = json_object_get(buffer_json, "uri");
	if (!json_is_string(path))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	buffer->path = json_string_value(path);
	buffer->byte_length = json_integer_value(byte_length);
	if (!get_buffer_data(buffer, helper))
		return (false);
	return (true);
}

bool	get_buffers(t_helper *helper)
{
	json_t		*buffers;
	json_t		*buffer;
	uint32_t	i;

	buffers = json_object_get(helper->file, "buffers");
	if (!json_is_array(buffers))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	helper->buffers = ft_calloc(json_array_size(buffers), sizeof(t_buffer));
	if (!helper->buffers)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	helper->buffer_count = json_array_size(buffers);
	i = -1;
	while (++i < helper->buffer_count)
	{
		buffer = json_array_get(buffers, i);
		if (!get_buffer(buffer, helper->buffers + i, helper))
			return (false);
	}
	return (true);
}

static bool	get_buffer_view(json_t *buffer_view_json,
		t_buffer_view *buffer_view, t_helper *helper)
{
	json_t	*buffer;
	json_t	*byte_length;
	json_t	*byte_offset;

	buffer = json_object_get(buffer_view_json, "buffer");
	if (!json_is_integer(buffer))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	byte_length = json_object_get(buffer_view_json, "byteLength");
	if (!json_is_integer(byte_length))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	byte_offset = json_object_get(buffer_view_json, "byteOffset");
	if (!json_is_integer(byte_offset))
		ft_error(__FILE__, __LINE__, "no buffer view byte offset: continuing");
	buffer_view->byte_offset = json_integer_value(byte_offset);
	buffer_view->byte_length = json_integer_value(byte_length);
	buffer_view->buffer = json_integer_value(buffer);
	if (buffer_view->buffer > helper->buffer_count)
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	buffer_view->data = helper->buffers[buffer_view->buffer].data
		+ buffer_view->byte_offset;
	return (true);
}

bool	get_buffer_views(t_helper *helper)
{
	json_t		*buffer_views;
	json_t		*buffer_view;
	uint32_t	i;

	buffer_views = json_object_get(helper->file, "bufferViews");
	if (!json_is_array(buffer_views))
		return (ft_error(__FILE__, __LINE__, "gltf parsing error"), false);
	helper->buffer_view_count = json_array_size(buffer_views);
	helper->buffer_views = ft_calloc(helper->buffer_view_count,
			sizeof(t_buffer_view));
	if (!helper->buffer_views)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	i = -1;
	while (++i < helper->buffer_view_count)
	{
		buffer_view = json_array_get(buffer_views, i);
		if (!get_buffer_view(buffer_view, helper->buffer_views + i, helper))
			return (false);
	}
	return (true);
}
