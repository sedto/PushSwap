/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 16:32:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/10 18:28:55 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Frees the memory allocated for the split strings in case of an error */
static void	free_list(char **list, int cnt)
{
	int	i;

	i = 0;
	while (i < cnt)
	{
		free(list[i]);
		i++;
	}
	free(list);
}

/* Counts the number of words in the string based on the separator */
static int	count_words(char *s, char sep)
{
	int	cnt;

	cnt = 0;
	while (*s)
	{
		while (*s == sep)
			s++;
		if (*s)
		{
			cnt++;
			while (*s && *s != sep)
				s++;
		}
	}
	return (cnt);
}

/* Creates a duplicate of a string with specified size */
static char	*ft_strndup(char *str, int size)
{
	char	*word;
	int		i;

	i = 0;
	word = (char *)malloc((size + 1) * sizeof(char));
	if (!word)
		return (NULL);
	while (i < size)
	{
		word[i] = str[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

char	**ft_split(char *str, char sep)
{
	char	**list;
	int		i;
	int		start;
	int		words;

	list = (char **)malloc((count_words(str, sep) + 1) * sizeof(char *));
	if (!list)
		return (NULL);
	i = 0;
	words = 0;
	while (str[i])
	{
		while (str[i] == sep)
			i++;
		start = i;
		while (str[i] && str[i] != sep)
			i++;
		if (i > start)
		{
			list[words] = ft_strndup(str + start, i - start);
			if (!list[words++])
				return (free_list(list, words), NULL);
		}
	}
	return (list[words] = NULL, list);
}
