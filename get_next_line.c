/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asurcouf <asurcouf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 15:00:12 by asurcouf          #+#    #+#             */
/*   Updated: 2025/05/15 14:47:05 by asurcouf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_line(int fd, char *saved_data)
{
	char	*buf;
	int		bytes_read;

	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
	{
		free(saved_data);
		return (NULL);
	}
	bytes_read = 1;
	while (!ft_strchr(saved_data, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buf);
			free(saved_data);
			return (NULL);
		}
		buf[bytes_read] = '\0';
		saved_data = ft_strjoin(saved_data, buf);
		if (!saved_data)
			break ;
	}
	return (free(buf), saved_data);
}

static char	*extract_line(char *saved_data)
{
	int		i;
	char	*line;

	i = 0;
	if (!saved_data || saved_data[0] == '\0')
		return (NULL);
	while (saved_data[i] && saved_data[i] != '\n')
		i++;
	if (saved_data[i] == '\n')
		i++;
	line = malloc((i + 1) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (saved_data[i] && saved_data[i] != '\n')
	{
		line[i] = saved_data[i];
		i++;
	}
	if (saved_data[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static	char	*update_saved_data(char *saved_data)
{
	int		i;
	int		j;
	char	*new_save;

	i = 0;
	while (saved_data[i] && saved_data[i] != '\n')
		i++;
	if (!saved_data[i] || !saved_data[i + 1])
	{
		free(saved_data);
		return (NULL);
	}
	i++;
	new_save = malloc((ft_strlen(saved_data) - i + 1) * sizeof(char));
	if (!new_save)
	{
		free(saved_data);
		return (NULL);
	}
	j = 0;
	while (saved_data[i])
		new_save[j++] = saved_data[i++];
	new_save[j] = '\0';
	return (free(saved_data), new_save);
}

char	*get_next_line(int fd)
{
	static char		*saved_data;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!saved_data)
	{
		saved_data = malloc(1);
		if (!saved_data)
			return (NULL);
		saved_data[0] = '\0';
	}
	saved_data = read_line(fd, saved_data);
	if (!saved_data)
		return (NULL);
	if (saved_data[0] == '\0')
	{
		free(saved_data);
		saved_data = NULL;
		return (NULL);
	}
	line = extract_line(saved_data);
	saved_data = update_saved_data(saved_data);
	return (line);
}
