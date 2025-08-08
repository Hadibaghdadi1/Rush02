/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

void	free_dict(t_dict *dict, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		free(dict[i].value);
		i++;
	}
	free(dict);
}

int	process_args(int argc, char **argv, char **dict_path, char **value)
{
	if (argc == 2)
	{
		*dict_path = "numbers.dict";
		*value = argv[1];
	}
	else if (argc == 3)
	{
		*dict_path = argv[1];
		*value = argv[2];
	}
	else
		return (0);
	if (!is_valid_number(*value))
		return (0);
	return (1);
}

int	handle_conversion(char *value, t_dict *dict, int dict_size)
{
	unsigned long long	num;

	num = ft_atoul(value);
	if (!convert_number(num, dict, dict_size))
	{
		ft_putstr("Dict Error\n");
		free_dict(dict, dict_size);
		return (0);
	}
	ft_putstr("\n");
	free_dict(dict, dict_size);
	return (1);
}

int	main(int argc, char **argv)
{
	char	*dict_path;
	char	*value;
	t_dict	*dict;
	int		dict_size;

	if (!process_args(argc, argv, &dict_path, &value))
	{
		ft_putstr("Error\n");
		return (1);
	}
	dict_size = parse_dict(dict_path, &dict);
	if (dict_size == 0)
	{
		ft_putstr("Dict Error\n");
		return (1);
	}
	if (!handle_conversion(value, dict, dict_size))
		return (1);
	return (0);
}
