/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   number_converter1.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

int	get_value_by_key(unsigned long long key, t_dict *dict, int dict_size)
{
	int	i;

	i = 0;
	while (i < dict_size)
	{
		if (dict[i].key == key)
		{
			ft_putstr(dict[i].value);
			return (1);
		}
		i++;
	}
	return (0);
}

unsigned long long	find_largest(unsigned long long n, t_dict *d, int size)
{
	int					i;
	unsigned long long	largest;

	largest = 0;
	i = 0;
	while (i < size)
	{
		if (d[i].key <= n && d[i].key > largest && d[i].key >= 100)
			largest = d[i].key;
		i++;
	}
	return (largest);
}

int	print_small_number(unsigned long long n, t_dict *d, int s)
{
	if (n == 0)
		return (1);
	if (n < 20 || (n < 100 && n % 10 == 0))
		return (get_value_by_key(n, d, s));
	if (n < 100)
	{
		get_value_by_key((n / 10) * 10, d, s);
		ft_putstr(" ");
		return (get_value_by_key(n % 10, d, s));
	}
	return (0);
}
