/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amdalal <amdalal@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 13:31:54 by amdalal           #+#    #+#             */
/*   Updated: 2026/01/12 19:33:11 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_bits(int max)
{
	int	bits;

	bits = 0;
	while (max > 0)
	{
		max >>= 1;
		bits++;
	}
	return (bits);
}

static int	get_bit(int num, int position)
{
	int	i;

	i = 0;
	while (i < position)
	{
		num = num / 2;
		i++;
	}
	return (num % 2);
}

static void	process_bit(t_stack *a, t_stack *b, t_opcounts *ops, int bit)
{
	int	size;
	int	j;

	size = stack_size(a);
	j = 0;
	while (j < size)
	{
		if (get_bit(a->top->index, bit) == 0)
			pb(a, b, ops);
		else
			ra(a, ops);
		j++;
	}
}

void	sort_complex(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	max_bits;
	int	max_index;
	int	i;

	if (!a || !b)
		return ;
	assign_indices(a);
	max_index = stack_size(a) - 1;
	max_bits = count_bits(max_index);
	i = 0;
	while (i < max_bits)
	{
		process_bit(a, b, ops, i);
		while (!stack_is_empty(b))
			pa(a, b, ops);
		i++;
	}
}
