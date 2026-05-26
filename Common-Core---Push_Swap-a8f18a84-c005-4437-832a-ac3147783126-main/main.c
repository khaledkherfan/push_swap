/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 17:59:41 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:10:19 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_opcounts(t_opcounts *ops)
{
	ops->sa = 0;
	ops->sb = 0;
	ops->ss = 0;
	ops->pa = 0;
	ops->pb = 0;
	ops->ra = 0;
	ops->rb = 0;
	ops->rr = 0;
	ops->rra = 0;
	ops->rrb = 0;
	ops->rrr = 0;
	ops->total = 0;
}

void	execute_sort(t_stack *a, t_stack *b, t_opcounts *ops,
		t_strategy strategy)
{
	if (strategy == Simple)
		sort_simple(a, b, ops);
	else if (strategy == Medium)
		sort_medium(a, b, ops);
	else if (strategy == Complex)
		sort_complex(a, b, ops);
	else
		sort_adaptive(a, b, ops);
}

static int	init_stacks(t_stack **a, t_stack **b, int argc, char **argv)
{
	*a = parse_arg(argc, argv);
	if (!*a)
		return (0);
	if (stack_is_sorted(*a))
	{
		stack_free(*a);
		return (0);
	}
	*b = stack_new();
	if (!*b)
	{
		print_error();
		stack_free(*a);
		return (0);
	}
	return (1);
}

static void	run_sort(t_stack *a, t_stack *b, int argc, char **argv)
{
	t_opcounts	ops;
	t_strategy	strategy;
	double		disorder;

	init_opcounts(&ops);
	strategy = parse_strategy(argc, argv);
	disorder = compute_disorder(a);
	execute_sort(a, b, &ops, strategy);
	if (is_bench_mode(argc, argv))
		print_benchmark(&ops, disorder, strategy);
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	if (!init_stacks(&a, &b, argc, argv))
		return (1);
	run_sort(a, b, argc, argv);
	stack_free(a);
	stack_free(b);
	return (0);
}
