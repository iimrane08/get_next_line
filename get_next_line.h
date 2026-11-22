/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 08:55:08 by aisabri           #+#    #+#             */
/*   Updated: 2026/11/22 19:42:14 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 4
# endif

char	*get_next_line(int fd);
size_t	ft_strlen(const char *str);
char	*ft_strcat(char *dest, char *src);
char	*ft_strdup(char *str);
char	*ft_strjoin(char *stach, char *buffer);
char	*ft_readline(char *stach, int fd);

#endif