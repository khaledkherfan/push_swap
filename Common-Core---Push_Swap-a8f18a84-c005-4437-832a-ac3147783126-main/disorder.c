/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 17:55:05 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:08:11 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_inversions(t_stack *stack)
{
	int		mistakes;
	t_node	*node_i;
	t_node	*node_j;
	int		i;

	mistakes = 0;
	node_i = stack->top;
	i = 0;
	while (i < stack->size - 1)
	{
		node_j = node_i->next;
		while (node_j)
		{
			if (node_i->value > node_j->value)
				mistakes++;
			node_j = node_j->next;
		}
		node_i = node_i->next;
		i++;
	}
	return (mistakes);
}

double	compute_disorder(t_stack *stack)
{
	int	total_pairs;
	int	mistakes;

	if (!stack || !stack->top || stack->size <= 1)
		return (0.0);
	mistakes = count_inversions(stack);
	total_pairs = (stack->size * (stack->size - 1)) / 2;
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}

char	*get_disorder_category(double disorder)
{
	if (disorder < 20.0)
		return ("Low disorder (almost sorted)");
	else if (disorder < 50.0)
		return ("Medium disorder");
	else
		return ("High disorder");
}

void	print_disorder_info(t_stack *stack)
{
	double	disorder;
	char	*str;

	if (!stack)
		return ;
	disorder = compute_disorder(stack);
	str = get_disorder_category(disorder);
	bench_puts("[info] Disorder: ");
	ft_putnbr((int)disorder);
	bench_puts(".");
	ft_putnbr((int)((disorder - (int)disorder) * 100));
	bench_puts("\n");
	bench_puts("[info] disorder category: ");
	bench_puts(str);
	bench_puts("\n");
}
