/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amdalal <amdalal@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 13:30:49 by amdalal           #+#    #+#             */
/*   Updated: 2026/01/12 19:41:45 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_min_to_b(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	min_pos;
	int	size;

	if (!a || !b || stack_is_empty(a))
		return ;
	min_pos = stack_get_min(a);
	min_pos = stack_find_position(a, min_pos);
	size = stack_size(a);
	if (min_pos <= size / 2)
	{
		while (min_pos > 0)
		{
			ra(a, ops);
			min_pos--;
		}
	}
	else
	{
		while (min_pos < size)
		{
			rra(a, ops);
			min_pos++;
		}
	}
	pb(a, b, ops);
}

static void	sort_larger(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	to_push;

	to_push = a->size - 3;
	while (to_push-- > 0)
		push_min_to_b(a, b, ops);
	sort_three(a, ops);
	while (!stack_is_empty(b))
		pa(a, b, ops);
}

void	sort_simple(t_stack *a, t_stack *b, t_opcounts *ops)
{
	if (!a || !b || a->size <= 1 || stack_is_sorted(a))
		return ;
	if (a->size == 2)
	{
		if (stack_get_at(a, 0) > stack_get_at(a, 1))
			sa(a, ops);
		return ;
	}
	if (a->size == 3)
		return (sort_three(a, ops));
	if (a->size == 4)
		return (sort_four(a, b, ops));
	sort_larger(a, b, ops);
}
