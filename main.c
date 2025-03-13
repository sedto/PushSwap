/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 16:51:27 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 12:54:40 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Selects appropriate sorting method based on stack size */
static void	handle_sort(t_element **a, t_element **b)
{
	if (list_length(*a) == 2)
	{
		if (((*a)->value == INT_MIN && (*a)->next->value == INT_MAX)
			|| ((*a)->value == INT_MAX && (*a)->next->value == INT_MIN))
		{
			if ((*a)->value > (*a)->next->value)
				sa(a, false);
			else
				ra(a, false);
			return ;
		}
	}
	if (!is_stack_sorted(*a))
	{
		if (list_length(*a) == 2)
			sa(a, false);
		else if (list_length(*a) == 3)
			sort_three(a);
		else
			sort_stack(a, b);
	}
}

/* Creates stack from input arguments */
static int	init_stack(t_element **a, int argc, char **argv, bool *is_split)
{
	char	**split_args;

	if (argc == 1)
		return (0);
	if (argc == 2 && !argv[1][0])
	{
		write(2, "Error\n", 6);
		return (1);
	}
	else if (argc == 2)
	{
		split_args = ft_split(argv[1], ' ');
		if (!split_args || !split_args[0])
		{
			if (split_args)
				free_str_array(split_args);
			write(2, "Error\n", 6);
			return (1);
		}
		*is_split = true;
		list_init(a, split_args, *is_split);
	}
	else
		list_init(a, argv + 1, *is_split);
	return (2);
}

int	main(int argc, char **argv)
{
	t_element	*a;
	t_element	*b;
	bool		is_split;
	int			ret;

	a = NULL;
	b = NULL;
	is_split = false;
	ret = init_stack(&a, argc, argv, &is_split);
	if (ret < 2)
		return (ret);
	handle_sort(&a, &b);
	free_stack(&a);
	return (0);
}
