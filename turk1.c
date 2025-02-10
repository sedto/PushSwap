/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:43:39 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 18:44:29 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * Met à jour les positions actuelles des éléments dans la pile et détermine
 * si chaque élément est au-dessus ou en-dessous de la médiane.
 * Cette information est cruciale pour optimiser les rotations.
 */
void	update_positions(t_element *list)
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
 * Pour chaque élément de B, trouve le plus petit élément plus grand dans A
 * qui deviendra sa cible. Si aucun élément plus grand n'existe,
 * cible le plus petit élément de A (pour une rotation complète).
 */
static void	assign_target_nodes(t_element *a, t_element *b)
{
	t_element	*current_a;
	t_element	*target;
	long		best_value;

	while (b)
	{
		best_value = LONG_MAX;
		target = NULL;
		current_a = a;
		while (current_a)
		{
			if (current_a->value > b->value && current_a->value < best_value)
			{
				best_value = current_a->value;
				target = current_a;
			}
			current_a = current_a->next;
		}
		if (!target)
			b->target_node = find_smallest(a);
		else
			b->target_node = target;
		b = b->next;
	}
}

/*
 * Calcule le coût total pour déplacer chaque élément de B vers sa position
 * cible dans A. Le coût dépend de la position actuelle de l'élément et de
 * sa cible, ainsi que de leur position par rapport à la médiane.
 */
void	calculate_push_costs(t_element *a, t_element *b)
{
	int	len_a;
	int	len_b;

	len_a = list_length(a);
	len_b = list_length(b);
	while (b)
	{
		b->push_price = b->current_position;
		if (!b->above_median)
			b->push_price = len_b - b->current_position;
		if (b->target_node->above_median)
			b->push_price += b->target_node->current_position;
		else
			b->push_price += len_a - b->target_node->current_position;
		b = b->next;
	}
}

/*
 * Identifie l'élément de B dont le déplacement vers A sera le moins coûteux
 * en nombre d'opérations.
 * Marque cet élément comme étant le moins cher à déplacer.
 */
void	mark_cheapest_node(t_element *b)
{
	long		lowest_cost;
	t_element	*cheapest;

	if (!b)
		return ;
	lowest_cost = LONG_MAX;
	cheapest = NULL;
	while (b)
	{
		if (b->push_price < lowest_cost)
		{
			lowest_cost = b->push_price;
			cheapest = b;
		}
		b = b->next;
	}
	if (cheapest)
		cheapest->cheapest = true;
}

/*
 * Initialise toutes les informations nécessaires pour l'algorithme de tri :
 * - Positions actuelles et statut par rapport à la médiane
 * - Nœuds cibles dans A pour chaque élément de B
 * - Coûts de déplacement
 * - Identification du mouvement le moins coûteux
 */
void	init_nodes(t_element *a, t_element *b)
{
	update_positions(a);
	update_positions(b);
	assign_target_nodes(a, b);
	calculate_push_costs(a, b);
	mark_cheapest_node(b);
}
