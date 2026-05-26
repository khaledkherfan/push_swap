/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_revers_rotate.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:11:56 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:15:55 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rrb(t_stack *b, t_opcounts *ops)
{
	t_node	*last;
	t_node	*second_last;

	if (!b || !b->top || !b->top->next)
		return ;
	last = b->top;
	second_last = NULL;
	while (last->next)
	{
		second_last = last;
		last = last->next;
	}
	if (second_last)
		second_last->next = NULL;
	last->prev = NULL;
	last->next = b->top;
	if (b->top)
		b->top->prev = last;
	b->top = last;
	if (ops)
	{
		ops->total++;
		ops->rrb++;
	}
	write(1, "rrb\n", 4);
}

static void	reverse_rotate_stack(t_stack *stack)
{
	t_node	*last;
	t_node	*second_last;

	second_last = NULL;
	last = stack->top;
	while (last->next)
	{
		second_last = last;
		last = last->next;
	}
	second_last->next = NULL;
	last->prev = NULL;
	last->next = stack->top;
	if (stack->top)
		stack->top->prev = last;
	stack->top = last;
}

void	rrr(t_stack *a, t_stack *b, t_opcounts *ops)
{
	if (a && stack_size(a) >= 2)
		reverse_rotate_stack(a);
	if (b && stack_size(b) >= 2)
		reverse_rotate_stack(b);
	if (ops)
	{
		ops->total++;
		ops->rrr++;
	}
	write(1, "rrr\n", 4);
}
