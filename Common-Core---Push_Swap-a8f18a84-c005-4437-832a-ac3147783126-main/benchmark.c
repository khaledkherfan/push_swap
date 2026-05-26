/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 17:54:47 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:04:30 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_operation_counts(t_opcounts *ops)
{
	bench_puts("[bench] total_ops: ");
	ft_putnbr(ops->total);
	bench_puts("\n[bench] sa: ");
	ft_putnbr(ops->sa);
	bench_puts(" sb: ");
	ft_putnbr(ops->sb);
	bench_puts(" ss: ");
	ft_putnbr(ops->ss);
	bench_puts(" pa: ");
	ft_putnbr(ops->pa);
	bench_puts(" pb: ");
	ft_putnbr(ops->pb);
	bench_puts("\n[bench] ra: ");
	ft_putnbr(ops->ra);
	bench_puts(" rb: ");
	ft_putnbr(ops->rb);
	bench_puts(" rr: ");
	ft_putnbr(ops->rr);
	bench_puts(" rra: ");
	ft_putnbr(ops->rra);
	bench_puts(" rrb: ");
	ft_putnbr(ops->rrb);
	bench_puts(" rrr: ");
	ft_putnbr(ops->rrr);
	bench_puts("\n");
}

void	print_benchmark(t_opcounts *ops, double disorder, t_strategy strategy)
{
	int	integer;
	int	decimal;

	if (!ops)
		return ;
	integer = (int)(disorder * 100);
	decimal = ((int)(disorder * 10000) % 100);
	if (decimal < 0)
		decimal = -decimal;
	bench_puts("[bench] disorder: ");
	ft_putnbr(integer);
	bench_puts(".");
	if (decimal < 10)
		bench_puts("0");
	ft_putnbr(decimal);
	bench_puts("%\n");
	bench_puts("[bench] strategy: ");
	bench_puts(get_strategy_name(strategy));
	bench_puts(" / ");
	bench_puts(get_complexity_string(strategy, disorder));
	bench_puts("\n");
	print_operation_counts(ops);
}

char	*get_strategy_name(t_strategy strategy)
{
	if (strategy == Simple)
		return ("Simple");
	else if (strategy == Medium)
		return ("Medium");
	else if (strategy == Complex)
		return ("Complex");
	else if (strategy == Adaptive)
		return ("Adaptive");
	return ("Adaptive");
}

static char	*get_complexity_adaptive(double disorder)
{
	if (disorder < 0.2)
		return ("O(n²)");
	else if (disorder < 0.5)
		return ("O(n√n)");
	else
		return ("O(n log n)");
}

char	*get_complexity_string(t_strategy strategy, double disorder)
{
	char	*str;

	if (strategy == Simple)
		return ("O(n²)");
	else if (strategy == Medium)
		return ("O(n√n)");
	else if (strategy == Complex)
		return ("O(n log n)");
	str = get_complexity_adaptive(disorder);
	return (str);
}
