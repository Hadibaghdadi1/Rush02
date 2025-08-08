/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anonymous <anonymous@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/10 12:00:00 by anonymous         #+#    #+#             */
/*   Updated: 2023/09/10 12:00:00 by anonymous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RUSH_H
# define RUSH_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# define BUFFER_SIZE 4096
# define MAX_DICT_SIZE 100

typedef struct s_dict
{
	unsigned long long	key;
	char				*value;
}	t_dict;

/* dict_parser.c */
int					parse_dict(char *dict_path, t_dict **dict);
int					count_dict_lines(char *content);
int					fill_dict(t_dict *dict, char *content);
int					extract_key_value(char *line, unsigned long long *key,
						char **value);
char				*trim_spaces(char *str);
int					read_dict_file(char *path, char **content);
int					process_line(char *line, t_dict *dict, int *dict_size);
int					copy_value(char *value, char **dict_value);
int					copy_line(char *content, int start, int end, char **line);

/* number_converter.c */
int					convert_number(unsigned long long nb, t_dict *dict, int s);
int					print_small_number(unsigned long long n, t_dict *d, int s);
int					print_large_number(unsigned long long n, t_dict *d, int s);
unsigned long long	find_largest(unsigned long long n, t_dict *d, int s);
int					get_value_by_key(unsigned long long key, t_dict *dict,
						int size);
int					print_hundred(unsigned long long n, t_dict *d, int s);

/* utils.c */
int					ft_strlen(char *str);
void				ft_putstr(char *str);
int					is_valid_number(char *str);
unsigned long long	ft_atoul(char *str);
int					ft_strcmp(char *s1, char *s2);
char				*ft_strcat(char *dest, char *src);

#endif
