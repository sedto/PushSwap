/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 14:32:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/12 15:04:00 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <limits.h>
# include <stdbool.h>
# include <unistd.h>

typedef struct s_element
{
	int					value;
	int					current_position;
	int					push_price;
	bool				above_median;
	bool				cheapest;
	struct s_element	*target_node;
	struct s_element	*next;
	struct s_element	*prev;
}	t_element;

/* Fonctions de gestion des erreurs */
void		free_str_array(char **arr);
void		free_stack(t_element **stack);
void		handle_error(t_element **a, char **argv, bool flag);
int			check_syntax_error(char *s);
int			check_duplicate(t_element *a, int nbr);

/* Fonctions d'opérations de pile */
void		sa(t_element **stack_a, bool checker);
void		sb(t_element **stack_b, bool checker);
void		ss(t_element **stack_a, t_element **stack_b, bool checker);
void		pa(t_element **stack_a, t_element **stack_b, bool checker);
void		pb(t_element **stack_b, t_element **stack_a, bool checker);
void		ra(t_element **stack_a, bool checker);
void		rb(t_element **stack_b, bool checker);
void		rr(t_element **stack_a, t_element **stack_b, bool checker);
void		rra(t_element **stack_a, bool checker);
void		rrb(t_element **stack_b, bool checker);
void		rrr(t_element **stack_a, t_element **stack_b, bool checker);

/* Fonctions utilitaires */
char		**ft_split(char *str, char sep);
void		list_init(t_element **a, char **argv, bool is_split);
t_element	*find_last_node(t_element *list);
void		append_node(t_element **list, int value);
t_element	*find_smallest(t_element *list);
int			list_length(t_element *list);
t_element	*get_cheapest(t_element *list);
bool		is_stack_sorted(t_element *stack);

/* Fonctions de tri */
void		sort_three(t_element **a);
void		handle_five(t_element **a, t_element **b);
void		sort_stack(t_element **a, t_element **b);
void		finish_rotation(t_element **stack, t_element *top_node,
				char stack_name);
void		move_nodes(t_element **a, t_element **b);
void		update_node_positions(t_element *list);
void		init_nodes(t_element *a, t_element *b);

#endif