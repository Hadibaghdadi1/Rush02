/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dict_parser2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

int	copy_line(char *content, int line_start, int line_end, char **line)
{
	int	j;

	*line = (char *)malloc(line_end - line_start + 1);
	if (!*line)
		return (0);
	(*line)[line_end - line_start] = '\0';
	j = 0;
	while (line_start + j < line_end)
	{
		(*line)[j] = content[line_start + j];
		j++;
	}
	return (1);
}

int	copy_value(char *value, char **dict_value)
{
	int	j;

	*dict_value = (char *)malloc(ft_strlen(value) + 1);
	if (!*dict_value)
		return (0);
	j = 0;
	while (value[j])
	{
		(*dict_value)[j] = value[j];
		j++;
	}
	(*dict_value)[j] = '\0';
	return (1);
}

int	process_line(char *line, t_dict *dict, int *dict_size)
{
	char	*value;

	if (extract_key_value(line, &dict[*dict_size].key, &value))
	{
		if (!copy_value(value, &dict[*dict_size].value))
			return (0);
		(*dict_size)++;
	}
	return (1);
}

int	fill_dict(t_dict *dict, char *content)
{
	int		i;
	int		line_start;
	int		dict_size;
	char	*line;

	i = 0;
	dict_size = 0;
	while (content[i])
	{
		line_start = i;
		while (content[i] && content[i] != '\n')
			i++;
		if (i > line_start)
		{
			if (!copy_line(content, line_start, i, &line))
				return (0);
			if (!process_line(line, dict, &dict_size))
				return (0);
			free(line);
		}
		if (content[i])
			i++;
	}
	return (dict_size);
}
