/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   number_converter2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush.h"

int	print_hundred(unsigned long long n, t_dict *d, int s)
{
	if (n >= 100 && n < 1000)
	{
		get_value_by_key(n / 100, d, s);
		ft_putstr(" ");
		get_value_by_key(100, d, s);
		if (n % 100 != 0)
		{
			ft_putstr(" ");
			print_small_number(n % 100, d, s);
		}
		return (1);
	}
	return (0);
}

int	print_large_number(unsigned long long n, t_dict *d, int s)
{
	unsigned long long	largest;

	if (n == 0)
		return (get_value_by_key(0, d, s));
	if (n < 100)
		return (print_small_number(n, d, s));
	if (n < 1000)
		return (print_hundred(n, d, s));
	largest = find_largest(n, d, s);
	if (largest == 0)
		return (0);
	print_large_number(n / largest, d, s);
	ft_putstr(" ");
	get_value_by_key(largest, d, s);
	if (n % largest != 0)
	{
		ft_putstr(" ");
		print_large_number(n % largest, d, s);
	}
	return (1);
}

int	convert_number(unsigned long long nb, t_dict *dict, int dict_size)
{
	if (nb == 0)
		return (get_value_by_key(0, dict, dict_size));
	return (print_large_number(nb, dict, dict_size));
}
