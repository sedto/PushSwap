/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 15:42:54 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 15:48:20 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_element	*find_smallest(t_element *list)
{
	t_element	*small;

	small = list;
	while (list)
	{
		if (list->value < small->value)
			small = list;
		list = list->next;
	}
	return (small);
}

int	list_length(t_element *list)
{
	int	len;

	len = 0;
	while (list)
	{
		len++;
		list = list->next;
	}
	return (len);
}

t_element	*get_cheapest(t_element *list)
{
	t_element	*cheapest;
	long		best;

	cheapest = NULL;
	best = LONG_MAX;
	while (list)
	{
		if (list->push_price < best)
		{
			best = list->push_price;
			cheapest = list;
		}
		list = list->next;
	}
}
