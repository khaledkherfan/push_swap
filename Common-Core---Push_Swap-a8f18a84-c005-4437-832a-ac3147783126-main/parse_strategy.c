/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_strategy.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:30:05 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:30:28 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	parse_strategy(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (strcmp(argv[i], "--simple") == 0)
			return (Simple);
		else if (strcmp(argv[i], "--medium") == 0)
			return (Medium);
		else if (strcmp(argv[i], "--complex") == 0)
			return (Complex);
		else if (strcmp(argv[i], "--adaptive") == 0)
			return (Adaptive);
		i++;
	}
	return (Adaptive);
}

int	is_bench_mode(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (strcmp(argv[i], "--bench") == 0)
			return (1);
		i++;
	}
	return (0);
}
