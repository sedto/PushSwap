/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:58 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 12:56:16 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Bottom element becomes top element */
static void	rev_rotate(t_element **stack)
{
	t_element	*last;

	if (stack == NULL || *stack == NULL || (*stack)->next == NULL)
		return ;
	last = find_last_node(*stack);
	last->prev->next = NULL;
	last->next = *stack;
	last->prev = NULL;
	(*stack)->prev = last;
	*stack = last;
}

/* Reverse rotates stack A */
void	rra(t_element **stack_a, bool checker)
{
	rev_rotate(stack_a);
	if (!checker)
		write(1, "rra\n", 4);
}

/* Reverse rotates stack B */
void	rrb(t_element **stack_b, bool checker)
{
	rev_rotate(stack_b);
	if (!checker)
		write(1, "rrb\n", 4);
}

/* Reverse rotates both stacks */
void	rrr(t_element **stack_a, t_element **stack_b, bool checker)
{
	rev_rotate(stack_a);
	rev_rotate(stack_b);
	if (!checker)
		write(1, "rrr\n", 4);
}
