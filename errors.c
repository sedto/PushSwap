/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 14:34:18 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/11 17:38:25 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/*
free an array of char
used to free an array created by ft_split
*/
void	free_str_array(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

/*
free a linked list for stack a or stack b 
when the program is done or an error has occured
*/
void	free_stack(t_element **stack)
{
	t_element	*cur;
	t_element	*tmp;

	if (!stack)
		return ;
	cur = *stack;
	while (cur)
	{
		tmp = cur->next;
		free(cur);
		cur = tmp;
	}
	*stack = NULL;
}

/*
if an error has happend free the stack a
and free argv if he has been created by ft_split
and write Error\n
*/
void	handle_error(t_element **a, char **argv, bool flag)
{
	free_stack(a);
	if (flag)
		free_str_array(argv);
	write(2, "Error\n", 6);
	exit(1);
}

/*
check if the string condaints only digits return 1 if is invalide, 0 otherwise
*/
int	check_syntax_error(char *s)
{
	int	i;

	if (s == NULL || *s == '\0')
		return (1);
	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	if (s[i] == '\0')
		return (1);
	while (s[i] != '\0')
	{
		if (s[i] < '0' || s[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

/*
check if there is a number dupplicate in the stack a 
*/
int	check_duplicate(t_element *a, int nbr)
{
	if (a == NULL)
		return (0);
	while (a)
	{
		if (a->value == nbr)
			return (1);
		a = a->next;
	}
	return (0);
}
