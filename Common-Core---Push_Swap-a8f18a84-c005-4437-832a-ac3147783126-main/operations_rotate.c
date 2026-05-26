/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rotate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 18:01:07 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:21:43 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *a, t_opcounts *ops)
{
	t_node	*first;
	t_node	*last;

	if (!a || !a->top || !a->top->next)
		return ;
	first = a->top;
	a->top = first->next;
	if (a->top)
		a->top->prev = NULL;
	last = a->top;
	while (last->next)
		last = last->next;
	last->next = first;
	first->prev = last;
	first->next = NULL;
	if (ops)
	{
		ops->total++;
		ops->ra++;
	}
	write(1, "ra\n", 3);
}

void	rb(t_stack *b, t_opcounts *ops)
{
	t_node	*first;
	t_node	*last;

	if (!b || !b->top || !b->top->next)
		return ;
	first = b->top;
	b->top = first->next;
	if (b->top)
		b->top->prev = NULL;
	last = b->top;
	while (last->next)
		last = last->next;
	last->next = first;
	first->prev = last;
	first->next = NULL;
	if (ops)
	{
		ops->total++;
		ops->rb++;
	}
	write(1, "rb\n", 3);
}

static void	rotate_stack(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	first = stack->top;
	stack->top = first->next;
	if (stack->top)
		stack->top->prev = NULL;
	last = stack->top;
	while (last->next)
		last = last->next;
	last->next = first;
	first->prev = last;
	first->next = NULL;
}

void	rr(t_stack *a, t_stack *b, t_opcounts *ops)
{
	if (a && stack_size(a) >= 2)
		rotate_stack(a);
	if (b && stack_size(b) >= 2)
		rotate_stack(b);
	if (ops)
	{
		ops->total++;
		ops->rr++;
	}
	write(1, "rr\n", 3);
}

void	rra(t_stack *a, t_opcounts *ops)
{
	t_node	*last;
	t_node	*second_last;

	if (!a || !a->top || !a->top->next)
		return ;
	last = a->top;
	second_last = NULL;
	while (last->next)
	{
		second_last = last;
		last = last->next;
	}
	if (second_last)
		second_last->next = NULL;
	last->prev = NULL;
	last->next = a->top;
	if (a->top)
		a->top->prev = last;
	a->top = last;
	if (ops)
	{
		ops->total++;
		ops->rra++;
	}
	write(1, "rra\n", 4);
}
