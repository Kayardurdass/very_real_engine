/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_readbin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:48:15 by uanglade          #+#    #+#             */
/*   Updated: 2025/09/11 16:06:21 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_readbin(char *path, int *len)
{
	char	*ret;
	char	*tmp;
	char	buff[1000];
	int		fd;
	int		rc;

	if (!path || !len)
		return (NULL);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (NULL);
	ret = NULL;
	*len = 0;
	while ((rc = read(fd, buff, 1000)) > 0)
	{
		tmp = ret;
		ret = ft_calloc(*len + rc, sizeof(char));
		ft_memcpy(ret, tmp, *len * sizeof(char));
		ft_memcpy(&ret[*len], buff, rc * sizeof(char));
		free(tmp);
		*len += rc;
	}
	close(fd);
	return (ret);
}
