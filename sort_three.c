/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:11:50 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 12:57:37 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Checks if stack is in ascending order */
bool	is_stack_sorted(t_element *stack)
{
	if (!stack)
		return (true);
	while (stack->next)
	{
		if (stack->value > stack->next->value)
			return (false);
		stack = stack->next;
	}
	return (true);
}

/* Returns pointer to max value element */
t_element	*find_max_element(t_element *stack)
{
	int			max_value;
	t_element	*max_node;

	if (!stack)
		return (NULL);
	max_value = INT_MIN;
	max_node = NULL;
	while (stack)
	{
		if (stack->value > max_value)
		{
			max_value = stack->value;
			max_node = stack;
		}
		stack = stack->next;
	}
	return (max_node);
}

/* Sorts stack with 3 elements */
void	sort_three(t_element **a)
{
	t_element	*max_node;

	if (!a || !*a)
		return ;
	max_node = find_max_element(*a);
	if (*a == max_node)
		ra(a, false);
	else if ((*a)->next == max_node)
		rra(a, false);
	if ((*a)->value > (*a)->next->value)
		sa(a, false);
}

/* Special case handler for 5 elements */
void	handle_five(t_element **a, t_element **b)
{
	while (list_length(*a) > 3)
	{
		init_nodes(*a, *b);
		finish_rotation(a, find_smallest(*a), 'a');
		pb(b, a, false);
	}
}
