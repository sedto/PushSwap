/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 16:51:27 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/11 17:45:49 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_element	*a;
	t_element	*b;

	a = NULL;
	b = NULL;
	if (argc == 1 || !argv[1][0])
		return (1);
	else if (argc == 2)
		argv = ft_split(argv[1], argc == 2);
	list_init(&a, argv + 1, argc == 2);
	if (!is_stack_sorted(a))
	{
		if (list_length(a) == 2)
			sa(&a, false);
		else if (stack_len(a) == 3)
			sort_three(&a);
		else
			sort_stack(&a, &b);
	}
	free_stack(&a, &b);
			
	}
