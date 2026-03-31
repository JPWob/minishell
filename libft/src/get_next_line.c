/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/08 19:51:45 by maeglin           #+#    #+#             */
/*   Updated: 2025/01/04 14:47:56 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*read_line(int fd, char *mem, char *buffer)
{
	ssize_t	read_buffer;
	char	*tmp;

	read_buffer = 1;
	while (read_buffer > 0)
	{
		read_buffer = read(fd, buffer, BUFFER_SIZE);
		if (read_buffer == -1)
		{
			free(mem);
			return (NULL);
		}
		else if (read_buffer == 0)
			break ;
		buffer[read_buffer] = '\0';
		if (!mem)
			mem = ft_strdup("");
		tmp = mem;
		mem = ft_strjoin(tmp, buffer);
		free(tmp);
		tmp = NULL;
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	return (mem);
}

static char	*trim_line(char *line)
{
	char	*mem;
	ssize_t	i;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	if (line[i] == 0 || line[1] == 0)
		return (NULL);
	mem = ft_substr(line, i + 1, ft_strlen(line) - i);
	if (*mem == '\0')
	{
		free(mem);
		mem = NULL;
	}
	line[i + 1] = '\0';
	return (mem);
}

char	*get_next_line(int fd)
{
	static char	*mem[MAX_FD];
	char		*line;
	char		*buffer;

	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(mem[fd]);
		free(buffer);
		mem[fd] = NULL;
		buffer = NULL;
		return (NULL);
	}
	if (!buffer)
		return (NULL);
	line = read_line(fd, mem[fd], buffer);
	free(buffer);
	buffer = NULL;
	if (!line)
		return (NULL);
	mem[fd] = trim_line(line);
	return (line);
}
