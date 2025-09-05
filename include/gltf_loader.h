/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gltf_loader.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 07:29:26 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/05 05:45:45 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GLTF_LOADER_H
# define GLTF_LOADER_H

# include "types.h"
# include <stdbool.h>

// gltf_loader
bool	import_gltf_from_path(const char *path, t_scene *scene);
void	print_mesh_info(t_mesh *mesh);
void	print_scene_info(t_scene *scene);

#endif
