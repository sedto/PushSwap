/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 13:57:01 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 17:15:17 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	pa(t_element **stack_a, t_element **stack_b, bool checker)
{
	push(stack_a, stack_b);
	if (!checker)
		write(1, "pa\n", 3);
}

void	pb(t_element **stack_b, t_element **stack_a, bool checker)
{
	push(stack_b, stack_a);
	if (!checker)
		write(1, "pb\n", 3);
}
/*
📌 Résumé de push() :
1️⃣ On vérifie si `src` est vide, si oui, on ne fait rien.
2️⃣ On stocke `top_src` (l'ancien sommet de `src`).
3️⃣ On met `src` sur le deuxième élément (`*src = (*src)->next`).
4️⃣ Si `src` n'est pas vide, on met `prev` du nouveau sommet à `NULL`.
5️⃣ On détache `top_src` en mettant `prev = NULL`.
6️⃣ Si `dest` est vide, `top_src` devient le premier élément.
7️⃣ Sinon, `top_src` est ajouté en haut de `dest`, et les liens sont mis à jour.
*/
