/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 08:57:15 by aisabri           #+#    #+#             */
/*   Updated: 2026/11/22 19:12:03 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_readline(char *stach, int fd)
{
	char	*buffer;
	int		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(stach, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			if (stach)
				free(stach);
			free(buffer);
			return (NULL);
		}
		buffer[bytes] = '\0';
		stach = ft_strjoin(stach, buffer);
	}
	free(buffer);
	return(stach);
}

char	*get_next_line(int fd)
{
	static char	*stach;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
}
