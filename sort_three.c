/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:11:50 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 18:40:30 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * Vérifie si une pile est triée dans l'ordre croissant
 * Retourne true si la pile est triée, false sinon
 */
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

/*
 * Trouve l'élément avec la plus grande valeur dans la pile
 * Retourne un pointeur vers le plus grand élément
 */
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

/*
 * Trie une pile de trois éléments de manière optimisée
 * Utilise une stratégie basée sur la position du plus grand élément
 */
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

/*
 * Gère le tri de cinq éléments en utilisant deux piles
 * Pousse les deux plus grands éléments vers B, trie A, puis fusionne
 */
void	handle_five(t_element **a, t_element **b)
{
	while (list_length(*a) > 3)
	{
		init_nodes(*a, *b);
		finish_rotation(a, find_smallest(*a), 'a');
		pb(b, a, false);
	}
}
