/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:40:52 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 20:03:42 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack *a, t_opcounts *ops)
{
	int	first;
	int	second;
	int	third;

	if (!a || a->size != 3)
		return ;
	first = stack_get_at(a, 0);
	second = stack_get_at(a, 1);
	third = stack_get_at(a, 2);
	if (first > second && second < third && first < third)
		sa(a, ops);
	else if (first > second && second > third)
	{
		sa(a, ops);
		rra(a, ops);
	}
	else if (first > second && second < third && first > third)
		ra(a, ops);
	else if (first < second && second > third && first < third)
	{
		sa(a, ops);
		ra(a, ops);
	}
	else if (first < second && second > third && first > third)
		rra(a, ops);
}

void	sort_five(t_stack *a, t_stack *b, t_opcounts *ops)
{
	if (!a || !b)
		return ;
	push_min_to_b(a, b, ops);
	push_min_to_b(a, b, ops);
	sort_three(a, ops);
	pa(a, b, ops);
	pa(a, b, ops);
}

void	sort_four(t_stack *a, t_stack *b, t_opcounts *ops)
{
	push_min_to_b(a, b, ops);
	sort_three(a, ops);
	pa(a, b, ops);
}
