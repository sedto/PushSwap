/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:55 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 12:56:56 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Top element becomes bottom element */
static void	rotate(t_element **stack)
{
	t_element	*first;
	t_element	*last;

	if (stack == NULL || *stack == NULL || (*stack)->next == NULL)
		return ;
	first = *stack;
	last = find_last_node(*stack);
	*stack = first->next;
	(*stack)->prev = NULL;
	last->next = first;
	first->prev = last;
	first->next = NULL;
}

/* Rotates stack A */
void	ra(t_element **stack_a, bool checker)
{
	rotate(stack_a);
	if (!checker)
		write(1, "ra\n", 3);
}

/* Rotates stack B */
void	rb(t_element **stack_b, bool checker)
{
	rotate(stack_b);
	if (!checker)
		write(1, "rb\n", 3);
}

/* Rotates both stacks */
void	rr(t_element **stack_a, t_element **stack_b, bool checker)
{
	rotate(stack_a);
	rotate(stack_b);
	if (!checker)
		write(1, "rr\n", 3);
}
