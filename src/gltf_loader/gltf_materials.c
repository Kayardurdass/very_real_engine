/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_materials.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 02:05:54 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:55:40 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gltf_loader_internal.h"

static bool	get_image(json_t *image_json, t_image *image, t_helper *helper)
{
	json_t	*mime_type;
	json_t	*path;
	char	*full_path;

	mime_type = json_object_get(image_json, "mimeType");
	if (!json_is_string(mime_type))
		return (ft_error(__FILE__, __LINE__, "img type not string"), false);
	if (ft_strcmp(json_string_value(mime_type), "image/x-xpixmap"))
		return (ft_error(__FILE__, __LINE__, "textures not xpm"), false);
	path = json_object_get(image_json, "uri");
	if (!json_is_string(path))
		return (ft_error(__FILE__, __LINE__, "path not string"), false);
	full_path = ft_strjoin(helper->dir_path, json_string_value(path));
	if (!full_path)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	(void)image;
	return (free(full_path), true);
}

static bool	get_images(t_helper *helper)
{
	json_t		*images;
	json_t		*image;
	uint32_t	i;

	images = json_object_get(helper->file, "images");
	if (!json_is_array(images))
		return (ft_error(__FILE__, __LINE__, "Warning: no images"), true);
	helper->image_count = json_array_size(images);
	helper->images = ft_calloc(helper->image_count, sizeof(t_image));
	if (!helper->images)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	i = -1;
	while (++i < helper->image_count)
	{
		image = json_array_get(images, i);
		if (!get_image(image, &helper->images[i], helper))
			return (false);
	}
	return (true);
}

static bool	get_material(json_t *material_json, t_material *material,
															t_helper *helper)
{
	json_t	*index;
	json_t	*name;

	name = json_object_get(material_json, "name");
	if (!json_is_string(name))
		return (ft_error(__FILE__, __LINE__, "name not stirng"), false);
	index = json_object_get(json_object_get(json_object_get(material_json,
					"pbrMetallicRoughness"), "baseColorTexture"), "index");
	if (!json_is_integer(index))
		return (ft_error(__FILE__, __LINE__, "texture index not int"), true);
	if (json_integer_value(index) >= helper->texture_count)
		return (ft_error(__FILE__, __LINE__, "incorr texture index"), false);
	material->texture = json_integer_value(index);
	material->name = (char *)json_string_value(name);
	return (true);
}

static bool	get_textures(t_helper *helper)
{
	json_t		*textures;
	json_t		*texture;
	json_t		*image;
	uint32_t	i;

	textures = json_object_get(helper->file, "textures");
	if (!json_is_array(textures))
		return (ft_error(__FILE__, __LINE__, "No textures"), false);
	helper->texture_count = json_array_size(textures);
	helper->textures = ft_calloc(helper->texture_count, sizeof(uint32_t));
	if (!helper->textures)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	i = -1;
	while (++i < helper->texture_count)
	{
		texture = json_array_get(textures, i);
		image = json_object_get(texture, "source");
		if (!json_is_integer(image) || json_integer_value(image)
			>= helper->image_count)
			return (ft_error(__FILE__, __LINE__, "incorr tex index"), false);
		helper->textures[i] = json_integer_value(image);
	}
	return (true);
}

bool	get_materials(t_helper *helper)
{
	json_t		*materials;
	json_t		*material;
	uint32_t	i;
	uint32_t	count;

	if (!get_images(helper))
		return (false);
	if (!get_textures(helper))
		return (false);
	materials = json_object_get(helper->file, "materials");
	if (!json_is_array(materials))
		return (ft_error(__FILE__, __LINE__, "Warning: no materials"), true);
	count = json_array_size(materials);
	helper->material_count = count;
	helper->materials = ft_calloc(count, sizeof(t_material));
	if (!helper->materials)
		return (ft_error(__FILE__, __LINE__, "malloc fail"), false);
	i = -1;
	while (++i < count)
	{
		material = json_array_get(materials, i);
		if (!get_material(material, &helper->materials[i], helper))
			return (false);
	}
	return (true);
}
