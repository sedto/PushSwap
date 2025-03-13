/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:45 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/13 13:02:10 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Exchanges top two elements */
static void	swap(t_element **top)
{
	t_element	*first;
	t_element	*second;

	if (*top == NULL || top == NULL || (*top)->next == NULL)
		return ;
	first = *top;
	second = (*top)->next;
	first->next = second->next;
	if (second->next)
		second->next->prev = first;
	second->next = first;
	first->prev = second;
	second->prev = NULL;
	*top = second;
}

/* Swaps top two elements of stack A */
void	sa(t_element **stack_a, bool checker)
{
	swap(stack_a);
	if (!checker)
		write(1, "sa\n", 3);
}

/* Swaps top two elements of stack B */
void	sb(t_element **stack_b, bool checker)
{
	swap(stack_b);
	if (!checker)
		write(1, "sb\n", 3);
}

/* Swaps top elements of both stacks */
void	ss(t_element **stack_a, t_element **stack_b, bool checker)
{
	swap(stack_a);
	swap(stack_b);
	if (!checker)
		write(1, "ss\n", 3);
}
