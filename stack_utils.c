/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:32:40 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 18:37:32 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * Trouve et retourne le dernier élément de la liste.
 * Important pour les opérations d'ajout et de rotation.
 */
t_element	*find_last_node(t_element *list)
{
	if (!list)
		return (NULL);
	while (list->next)
		list = list->next;
	return (list);
}

/*
 * Ajoute un nouvel élément à la fin de la liste.
 * Initialise tous les champs avec des valeurs par défaut.
 */
void	append_node(t_element **list, int value)
{
	t_element	*new_node;
	t_element	*last;

	if (!list)
		return ;
	new_node = (t_element *) malloc(sizeof(t_element));
	if (!new_node)
		return ;
	new_node->value = value;
	new_node->next = NULL;
	new_node->current_position = 0;
	new_node->push_price = 0;
	new_node->above_median = false;
	new_node->cheapest = false;
	new_node->target_node = NULL;
	if (!*list)
	{
		*list = new_node;
		new_node->prev = NULL;
		return ;
	}
	last = find_last_node(*list);
	last->next = new_node;
	new_node->prev = last;
}

/*
 * Trouve l'élément avec la plus petite valeur dans la liste.
 * Utilisé pour le tri et la recherche de positions optimales.
 */
t_element	*find_smallest(t_element *list)
{
	t_element	*smallest_node;
	long		min_value;

	if (!list)
		return (NULL);
	min_value = LONG_MAX;
	smallest_node = NULL;
	while (list)
	{
		if (list->value < min_value)
		{
			min_value = list->value;
			smallest_node = list;
		}
		list = list->next;
	}
	return (smallest_node);
}

/*
 * Calcule et retourne la longueur de la liste.
 * Essentiel pour les calculs de position et les optimisations.
 */
int	list_length(t_element *list)
{
	int	len;

	if (!list)
		return (NULL);
	len = 0;
	while (list)
	{
		len++;
		list = list->next;
	}
	return (len);
}

/*
 * Trouve et retourne le nœud marqué comme le moins coûteux à déplacer.
 * Utilisé dans l'algorithme de tri pour optimiser les mouvements.
 */
t_element	*get_cheapest(t_element *list)
{
	if (!list)
		return (NULL);
	while (list)
	{
		if (list->cheapest)
			return (list);
		list = list->next;
	}
	return (NULL);
}
