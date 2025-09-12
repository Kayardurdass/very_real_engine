/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_readfile.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:12:19 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 15:58:43 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_readfile(char *path)
{
	char	*ret;
	char	*tmp;
	char	buff[1000];
	int		fd;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (NULL);
	ret = NULL;
	while (read(fd, buff, 1000) > 0)
	{
		tmp = ret;
		ret = ft_strndup(buff, ft_strlen(buff) + ft_strlen(ret) + 1);
		if (!ret)
			return (free(tmp), ret);
		ft_strlcat(&ret[ft_strlen(buff)], tmp, ft_strlen(tmp));
		free(tmp);
	}
	close(fd);
	return (ret);
}
