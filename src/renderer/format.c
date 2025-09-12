/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   format.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/12 22:26:17 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/12 22:26:43 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "renderer.h"
#include "utils.h"

bool	find_supported_formats(t_renderer *renderer, const VkFormat *candidates, int candidates_count, VkImageTiling tiling, VkFormatFeatureFlags features, VkFormat *format)
{
	for (int i = 0; i < candidates_count; i++)
	{
		VkFormatProperties props;
		vkGetPhysicalDeviceFormatProperties(renderer->physical_device, candidates[i], &props);
		if (tiling == VK_IMAGE_TILING_LINEAR && (props.linearTilingFeatures & features) == features)
			return (*format = candidates[i], 1);
		else if (tiling == VK_IMAGE_TILING_OPTIMAL && (props.optimalTilingFeatures & features) == features)
			return (*format = candidates[i], 1);
	}
	return (ERROR("Failed to find requested format"), 0);
}

bool	find_depth_format(t_renderer *renderer, VkFormat *format)
{
    return find_supported_formats(renderer,
        (VkFormat[]){VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT},
		3,
        VK_IMAGE_TILING_OPTIMAL,
        VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT,
		format
    );
}

