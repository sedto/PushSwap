/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:56:45 by dibsejra          #+#    #+#             */
/*   Updated: 2025/01/31 17:44:39 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	sa(t_element **stack_a, bool checker)
{
	swap(stack_a);
	if (checker == NULL)
		write(1, "sa\n", 3);
}

void	sb(t_element **stack_b, bool checker)
{
	swap(stack_b);
	if (checker == NULL)
		write(1, "sb\n", 3);
}

void	ss(t_element **stack_a, t_element **stack_b, bool checker)
{
	swap(stack_a);
	swap(stack_b);
	if (checker == NULL)
		write(1, "ss\n", 3);
}
/*
📌 Résumé de swap() :
1️⃣ On stocke `first` (l'ancien sommet de la pile `top`).
2️⃣ On stocke `second` (le deuxième élément, qui va devenir le premier).
3️⃣ On met `first->next` sur `third` pour le détacher de `second`.
4️⃣ On échange `first` et `second` en mettant à jour `prev` et `next`.
5️⃣ `top` pointe maintenant sur `second`, qui est le nouveau sommet de la pile.
*/
