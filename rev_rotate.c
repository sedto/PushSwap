/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:58 by dibsejra          #+#    #+#             */
/*   Updated: 2025/01/31 17:14:40 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	rra(t_element **stack_a, bool checker)
{
	rev_rotate(stack_a);
	if (checker == NULL)
		write(1, "rra\n", 4);
}

void	rrb(t_element **stack_b, bool checker)
{
	rev_rotate(stack_b);
	if (checker == NULL)
		write(1, "rrb\n", 4);
}

void	rrr(t_element **stack_a, t_element **stack_b, bool checker)
{
	rev_rotate(stack_a);
	rev_rotate(stack_b);
	if (checker == NULL)
		write(1, "rrr\n", 4);
}
/*
📌 Résumé de rev_rotate() en mode swap :
1️⃣ On stocke `last` (le dernier élément de la pile).
2️⃣ On met `last` en premier en modifiant `last->next = *stack`.
3️⃣ On met `*stack->prev = last` pour relier l'ancien premier à `last`.
4️⃣ Le dernier élément devient la nouvelle tête (`*stack = last`).
5️⃣ On met `last->prev = NULL` pour finaliser la modification.
*/
