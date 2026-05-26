/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 17:54:12 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:35:57 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_chunk_size(int size)
{
	int	chunk_size;

	if (size <= 0)
		return (1);
	chunk_size = 1;
	while (chunk_size * chunk_size < size)
		chunk_size++;
	if (size <= 100)
		return (chunk_size);
	else if (size <= 500)
		return (chunk_size + chunk_size / 2);
	else
		return (chunk_size * 2);
}

void	assign_indices(t_stack *a)
{
	t_node	*curr;
	t_node	*cmp;
	int		index;

	if (!a)
		return ;
	curr = a->top;
	while (curr)
	{
		index = 0;
		cmp = a->top;
		while (cmp)
		{
			if (cmp->value < curr->value)
				index++;
			cmp = cmp->next;
		}
		curr->index = index;
		curr = curr->next;
	}
}

void	push_back_sorted(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	max;
	int	max_pos;
	int	size;
	int	steps;

	while (!stack_is_empty(b))
	{
		max = stack_get_max(b);
		max_pos = stack_find_position(b, max);
		size = stack_size(b);
		if (max_pos <= size / 2)
		{
			while (max_pos-- > 0)
				rb(b, ops);
		}
		else
		{
			steps = size - max_pos;
			while (steps-- > 0)
				rrb(b, ops);
		}
		pa(a, b, ops);
	}
}

static void	push_chunks(t_stack *a, t_stack *b, t_opcounts *ops, int *data)
{
	int	chunk;
	int	pushed;

	chunk = data[0];
	pushed = data[1];
	if (a->top->index <= pushed)
	{
		pb(a, b, ops);
		if (b->size > 1)
			rb(b, ops);
		data[1]++;
	}
	else if (a->top->index <= pushed + chunk)
	{
		pb(a, b, ops);
		data[1]++;
	}
	else
		ra(a, ops);
}

void	sort_medium(t_stack *a, t_stack *b, t_opcounts *ops)
{
	int	data[2];
	int	size;

	if (!a || !b)
		return ;
	if (a->size <= 5)
		return (sort_simple(a, b, ops));
	assign_indices(a);
	size = stack_size(a);
	data[0] = get_chunk_size(size);
	data[1] = 0;
	while (data[1] < size)
		push_chunks(a, b, ops, data);
	push_back_sorted(a, b, ops);
}
