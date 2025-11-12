/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-bala <ael-bala@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 17:17:32 by ael-bala          #+#    #+#             */
/*   Updated: 2025/11/12 06:26:52 by ael-bala         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	read_to_leftover(int fd, char **leftover)
{
	char	*buffer;
	char	*tmp;
	ssize_t	bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read <= 0)
		return (free(buffer), bytes_read);
	buffer[bytes_read] = '\0';
	if (!*leftover)
		*leftover = ft_strdup(buffer);
	else
	{
		tmp = ft_strjoin(*leftover, buffer);
		if (!tmp)
			return (free(buffer), -1);
		free(*leftover);
		*leftover = tmp;
	}
	free(buffer);
	if (!*leftover)
		return (-1);
	return (bytes_read);
}

static void	ft_toomanylines(char **line, char **leftover)
{
	*line = ft_strdup(*leftover);
	free(*leftover);
	*leftover = NULL;
}

static char	*extract_line(char **leftover)
{
	char	*line;
	char	*tmp;
	char	*newline_pos;
	size_t	len;

	if (!*leftover || !**leftover)
	{
		if (*leftover)
		{
			free(*leftover);
			*leftover = NULL;
		}
		return (NULL);
	}
	newline_pos = ft_strchr(*leftover, '\n');
	if (newline_pos)
	{
		len = newline_pos - *leftover + 1;
		line = malloc(len + 1);
		if (!line)
			return (NULL);
		line[len] = '\0';
		while (len--)
			line[len] = (*leftover)[len];
		tmp = ft_strdup(newline_pos + 1);
		if (!tmp)
		{
			free(line);
			return (NULL);
		}
		free(*leftover);
		*leftover = tmp;
	}
	else
		ft_toomanylines(&line, leftover);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*leftover;
	int			read_result;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (!ft_strchr(leftover, '\n'))
	{
		read_result = read_to_leftover(fd, &leftover);
		if (read_result < 0)
		{
			free(leftover);
			leftover = NULL;
			return (NULL);
		}
		if (read_result == 0)
			break ;
	}
	return (extract_line(&leftover));
}
