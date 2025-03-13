/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:57:01 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 12:55:40 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Moves top element from src stack to dest stack */
static void	push(t_element **dest, t_element **src)
{
	t_element	*top_src;

	if (*src == NULL)
		return ;
	top_src = *src;
	*src = (*src)->next;
	if (*src)
		(*src)->prev = NULL;
	top_src->prev = NULL;
	if (*dest == NULL)
	{
		*dest = top_src;
		top_src->next = NULL;
	}
	else
	{
		top_src->next = *dest;
		top_src->next->prev = top_src;
		*dest = top_src;
	}
}

/* Pushes from B to A */
void	pa(t_element **stack_a, t_element **stack_b, bool checker)
{
	push(stack_a, stack_b);
	if (!checker)
		write(1, "pa\n", 3);
}

/* Pushes from A to B */
void	pb(t_element **stack_b, t_element **stack_a, bool checker)
{
	push(stack_b, stack_a);
	if (!checker)
		write(1, "pb\n", 3);
}
