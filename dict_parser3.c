/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dict_parser3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

int	read_dict_file(char *path, char **content)
{
	int		fd;
	int		bytes_read;
	char	buffer[BUFFER_SIZE + 1];

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	*content = (char *)malloc(1);
	if (!*content)
		return (0);
	(*content)[0] = '\0';
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		*content = realloc(*content, ft_strlen(*content) + bytes_read + 1);
		if (!*content)
			return (0);
		ft_strcat(*content, buffer);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	close(fd);
	return (1);
}

int	parse_dict(char *dict_path, t_dict **dict)
{
	char	*content;
	int		lines;
	int		dict_size;

	if (!read_dict_file(dict_path, &content))
		return (0);
	lines = count_dict_lines(content) + 1;
	*dict = (t_dict *)malloc(sizeof(t_dict) * (lines + 1));
	if (!*dict)
	{
		free(content);
		return (0);
	}
	dict_size = fill_dict(*dict, content);
	free(content);
	return (dict_size);
}
