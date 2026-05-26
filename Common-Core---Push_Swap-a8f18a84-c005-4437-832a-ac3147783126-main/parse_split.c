/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:28:32 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:29:08 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_words_ws(const char *s)
{
	int	count;

	count = 0;
	while (*s)
	{
		while (*s && is_space(*s))
			s++;
		if (*s)
		{
			count++;
			while (*s && !is_space(*s))
				s++;
		}
	}
	return (count);
}

static char	*substr_dup(const char *start, int len)
{
	char	*p;
	int		i;

	p = (char *)malloc((size_t)len + 1);
	if (!p)
		return (NULL);
	i = 0;
	while (i < len)
	{
		p[i] = start[i];
		i++;
	}
	p[len] = '\0';
	return (p);
}

static char	**alloc_array(const char *s, int *words)
{
	char	**arr;

	if (!s)
		return (NULL);
	*words = count_words_ws(s);
	arr = (char **)malloc(sizeof(char *) * (*words + 1));
	return (arr);
}

static int	extract_word(const char **s, char **arr, int i)
{
	const char	*start;
	int			len;

	start = *s;
	len = 0;
	while (**s && !is_space(**s))
	{
		len++;
		(*s)++;
	}
	arr[i] = substr_dup(start, len);
	if (!arr[i])
	{
		arr[i] = NULL;
		free_split(arr);
		return (0);
	}
	return (1);
}

char	**split_ws(const char *s)
{
	char	**arr;
	int		words;
	int		i;

	arr = alloc_array(s, &words);
	if (!arr)
		return (NULL);
	i = 0;
	while (*s)
	{
		while (*s && is_space(*s))
			s++;
		if (!*s)
			break ;
		if (!extract_word(&s, arr, i))
			return (NULL);
		i++;
	}
	arr[i] = NULL;
	return (arr);
}
