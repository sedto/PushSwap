/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:55 by dibsejra          #+#    #+#             */
/*   Updated: 2025/01/31 16:54:29 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_element **stack)
{
	t_element	*first;
	t_element	*last;

	if (stack == NULL || !*stack == NULL || (*stack)->next == NULL)
		return ;
	first = *stack;
	last = find_last_node(*stack);
	*stack = first->next;
	(*stack)->prev = NULL;
	last->next = first;
	first->prev = last;
	first->next = NULL;
}

void	ra(t_element **a, bool checker)
{
	rotate(a);
	if (checker == NULL)
		write(1, "ra\n", 3);
}

void	rb(t_element **b, bool checker)
{
	rotate(b);
	if (checker == NULL)
		write(1, "rb\n", 3);
}

void	rr(t_element **a, t_element **b, bool checker)
{
	rotate(a);
	rotate(b);
	if (checker == NULL)
		write(1, "rr\n", 3);
}

/*
📌 Résumé de rotate en mode swap
1️⃣ On stocke first (le premier élément de la pile).
2️⃣ On met first en dernier en modifiant last->next.
3️⃣ On met first->next = NULL pour le marquer comme dernier.
4️⃣ Le deuxième élément devient le premier (*stack = first->next).
*/