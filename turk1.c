/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:51:01 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/12 00:07:53 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Met à jour les positions et l'état par rapport à la médiane pour 
** chaque élément de la liste
*/
void	update_node_positions(t_element *list)
{
	int	position;
	int	median;

	if (!list)
		return ;
	position = 0;
	median = list_length(list) / 2;
	while (list)
	{
		list->current_position = position;
		list->above_median = (position <= median);
		list = list->next;
		position++;
	}
}

/*
** Trouve pour chaque élément de B son nœud cible optimal dans A
*/
static void	find_target_nodes(t_element *a, t_element *b)
{
	t_element	*curr_a;
	t_element	*target;
	long		best_value;

	while (b)
	{
		best_value = LONG_MAX;
		target = NULL;
		curr_a = a;
		while (curr_a)
		{
			if (curr_a->value > b->value && curr_a->value < best_value)
			{
				best_value = curr_a->value;
				target = curr_a;
			}
			curr_a = curr_a->next;
		}
		if (target)
			b->target_node = target;
		else
			b->target_node = find_smallest(a);
		b = b->next;
	}
}

/*
** Calcule les coûts de déplacement pour chaque élément de B vers A
*/
void	calculate_move_costs(t_element *a, t_element *b)
{
	int	len_a;
	int	len_b;

	len_a = list_length(a);
	len_b = list_length(b);
	while (b)
	{
		if (b->above_median)
			b->push_price = b->current_position;
		else
			b->push_price = len_b - b->current_position;
		if (b->target_node->above_median)
			b->push_price += b->target_node->current_position;
		else
			b->push_price += len_a - b->target_node->current_position;
		b = b->next;
	}
}
// POTENTIEL ERREUR ICI A VOIR LORS DES TESTS

/*
** Identifie l'élément de B le moins coûteux à déplacer
*/
void	find_cheapest_move(t_element *b)
{
	t_element	*cheapest;
	long		min_cost;

	if (!b)
		return ;
	min_cost = LONG_MAX;
	cheapest = NULL;
	while (b)
	{
		if (b->push_price < min_cost)
		{
			min_cost = b->push_price;
			cheapest = b;
		}
		b = b->next;
	}
	if (cheapest)
		cheapest->cheapest = true;
}
// A verifier egalement ici bug probablement venant d'ici

/*
** Initialise toutes les informations nécessaires pour le tri
*/
void	init_nodes(t_element *a, t_element *b)
{
	update_node_positions(a);
	update_node_positions(b);
	find_target_nodes(a, b);
	calculate_move_costs(a, b);
	find_cheapest_move(b);
}
