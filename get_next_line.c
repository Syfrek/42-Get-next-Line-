/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: racornu <racornu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:31:38 by racornu           #+#    #+#             */
/*   Updated: 2026/11/12 17:31:40 by racornu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	join_buffer(char **stash, char *buffer)
{
	char	*new_stash;

	new_stash = ft_strjoin(*stash, buffer);
	free(*stash);
	*stash = new_stash;
	if (!new_stash)
		return (-1);
	return (1);
}

static int	read_and_save(int fd, char **stash)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	while (!*stash || !ft_strchr(*stash, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buffer);
			return (-1);
		}
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		if (join_buffer(stash, buffer) < 0)
		{
			free(buffer);
			return (-1);
		}
	}
	free(buffer);
	return (0);
}

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

static void	clean_stash(char **stash)
{
	char	*new_stash;
	char	*after;

	after = ft_strchr(*stash, '\n');
	if (!after || !after[1])
	{
		free(*stash);
		*stash = NULL;
		return ;
	}
	after++;
	new_stash = ft_strjoin(after, "");
	if (!new_stash)
	{
		free(*stash);
		*stash = NULL;
		return ;
	}
	free(*stash);
	*stash = new_stash;
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_and_save(fd, &stash[fd]) < 0)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	clean_stash(&stash[fd]);
	return (line);
}
