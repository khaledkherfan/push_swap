/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:25:43 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:26:12 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

int	is_known_flag(const char *s)
{
	if (!s)
		return (0);
	return (strcmp(s, "--simple") == 0 || strcmp(s, "--medium") == 0
		|| strcmp(s, "--complex") == 0 || strcmp(s, "--adaptive") == 0
		|| strcmp(s, "--bench") == 0);
}

void	free_split(char **arr)
{
	int	i;

	i = 0;
	if (!arr)
		return ;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	print_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

int	check_duplicates(t_stack *st)
{
	t_node	*first;
	t_node	*second;

	if (!st || !st->top)
		return (0);
	first = st->top;
	while (first)
	{
		second = first->next;
		while (second)
		{
			if (first->value == second->value)
				return (1);
			second = second->next;
		}
		first = first->next;
	}
	return (0);
}
