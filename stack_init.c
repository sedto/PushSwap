/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 18:38:16 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/11 17:17:35 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
 * Convertit une chaîne en long avec gestion des dépassements
 * Prend en compte les signes + et - et les espaces
 */
static long	ft_atol(const char *str)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str && *str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		str++;
	}
	return (result * sign);
}

/*
 * Initialise la liste principale à partir des arguments
 * Vérifie la syntaxe, les doublons et les dépassements
 */
void	list_init(t_element **a, char **argv, bool is_split)
{
	long	num;
	char	*str;
	int		i;

	i = 0;
	while (argv[i])
	{
		str = argv[i];
		if (check_syntax_error(str))
			handle_error(a, argv, is_split);
		num = ft_atol(str);
		if (num > INT_MAX || num < INT_MIN)
			handle_error(a, argv, is_split);
		if (check_duplicate(*a, (int)num))
			handle_error(a, argv, is_split);
		append_node(a, (int)num);
		i++;
	}
}
