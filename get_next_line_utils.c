/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 08:54:12 by aisabri           #+#    #+#             */
/*   Updated: 2026/11/22 23:21:34 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}
char *ft_strdup(const char *s)
{
	char	*new;
	size_t	i;
	
	new = malloc(ft_strlen(s) + 1);
	if (!new)
		return (NULL);
	i = 0;
	while (s[i])
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}


char	*ft_strjoin(char *stach, char *buffer)
{
	char	*new;
	size_t	i;

	if (!buffer)
		return (NULL);
	new = malloc((ft_strlen(stach) + ft_strlen(buffer) + 1));
	if (!new)
	{
		free(buffer);
		return (NULL);
	}
	i = 0;
	while (stach[i])
	{
		new[i] = stach[i];
		i++;
	}
	free(buffer);
	new[i] = '\0';
	new = ft_strcat(new, buffer);
	return (new);
}
char	*ft_strchr(const char *s, int c)
{
	int	i;
	
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == c)
			return (&s[i]);
		i++;
	}
	return (NULL);
}
