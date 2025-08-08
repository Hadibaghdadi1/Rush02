/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dict_parser1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

int	count_dict_lines(char *content)
{
	int	i;
	int	count;

	if (!content)
		return (0);
	i = 0;
	count = 0;
	while (content[i])
	{
		if (content[i] == '\n')
			count++;
		i++;
	}
	return (count);
}

char	*trim_spaces(char *str)
{
	int	start;
	int	end;

	start = 0;
	while (str[start] == ' ' || str[start] == '\t')
		start++;
	end = ft_strlen(str) - 1;
	while (end > start && (str[end] == ' ' || str[end] == '\t'
			|| str[end] == '\n'))
		end--;
	str[end + 1] = '\0';
	return (str + start);
}

int	extract_key(char *line, unsigned long long *key)
{
	int		i;
	int		j;
	char	*key_str;

	i = 0;
	while (line[i] && line[i] >= '0' && line[i] <= '9')
		i++;
	if (i == 0)
		return (0);
	key_str = (char *)malloc(i + 1);
	if (!key_str)
		return (0);
	j = 0;
	while (j < i)
	{
		key_str[j] = line[j];
		j++;
	}
	key_str[j] = '\0';
	*key = ft_atoul(key_str);
	free(key_str);
	return (i);
}

int	extract_value(char *line, int i, char **value)
{
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] != ':')
		return (0);
	i++;
	*value = trim_spaces(line + i);
	return (1);
}

int	extract_key_value(char *line, unsigned long long *key, char **value)
{
	int	i;

	i = extract_key(line, key);
	if (i == 0)
		return (0);
	return (extract_value(line, i, value));
}
