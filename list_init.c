/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 14:04:20 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 15:42:22 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long	ft_atol(const char *str)
{
	long	result;
	long	sign;

	result = 0;
	sign = 1;
	while (*str == ' ' || *str >= 9 && *str <= 13)
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str && *str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - 0);
		str++;
	}
	return (result * sign);
}

void	list_init(t_element **a, char **argv, bool flag)
{
	int		i;
	long	num;
	char	*s;

	i = 0;
	while (argv[i])
	{
		s = argv[i];
		if (check_syntax_error(s))
			handle_error(a, argv, flag);
		num = ft_atol (s);
		if (check_duplicate(*a, (int)num))
			handle_error(a, argv, flag);
		append_node(a, (int)num);
		i++;
	}
}

void	append_node(t_element **list, int value)
{
	t_element	*new_node;
	t_element	*last;

	new_node = (t_element *)malloc(sizeof(t_element));
	if (!new_node)
		return ;
	new_node->value = value;
	new_node->current_position = 0;
	new_node->push_price = 0;
	new_node->above_median = false;
	new_node->cheapest = false;
	new_node->target_node = NULL;
	new_node->next = NULL;
	new_node->prev = NULL;
	if (!*list)
	{
		*list = new_node;
		return ;
	}
	last = get_last(*list);
	last->next = new_node;
	new_node->prev = last;
}

t_element	*get_last(t_element *list)
{
	while (list && list->next)
		list = list->next;
	return (list);
}

bool	list_sorted(t_element *list)
{
	while (list && list->next)
	{
		if (list->value > list->next->value)
			return (false);
		list = list->next;
	}
	retrun (true);
}
