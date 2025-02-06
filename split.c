/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 16:32:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/02/06 18:04:06 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_list_str(char **list, int cnt)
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

static int	fill_list(char *s, char sep, char **list)
{
	int	i;
	int	j;
	int	len;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == sep)
			i++;
		if (s[i] != '\0')
		{
			len = 0;
			while (s[i + len] && s[i + len] != sep)
				len++;
			list[j] = ft_strndup(s + i, len);
			if (!list[j])
				return (j);
			j++;
			i = i + len;
		}
	}
	list[j] = NULL;
	return (j);
}

char	**ft_split(char *s, char sep)
{
	char	**list;
	int		words;

	words = count_words(s, sep);
	list = (char **)malloc((words + 1) * sizeof(char *));
	if (!list)
		return (NULL);
	fill_list(s, sep, list);
	return (list);
}

/*
if (*s) est équivalent à if (*s != '\0')
if (!*s) est équivalent à if (*s == '\0')
*/