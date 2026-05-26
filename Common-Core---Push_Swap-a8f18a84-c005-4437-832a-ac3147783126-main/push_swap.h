/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap2.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:45:16 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 20:07:29 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

/* ************************************************************************** */
/*                              STRUCTURES                                    */
/* ************************************************************************** */

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*prev;
	struct s_node	*next;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	int				size;
}					t_stack;

typedef struct s_opcounts
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total;
}					t_opcounts;

typedef enum e_strategy
{
	Simple,
	Medium,
	Complex,
	Adaptive
}					t_strategy;

/* ************************************************************************** */
/*                          benchmark.c                                       */
/* ************************************************************************** */
void				print_benchmark(t_opcounts *ops, double disorder,
						t_strategy strategy);
char				*get_strategy_name(t_strategy strategy);
char				*get_complexity_string(t_strategy strategy,
						double disorder);

/* ************************************************************************** */
/*                          disorder.c                                        */
/* ************************************************************************** */
double				compute_disorder(t_stack *stack);
char				*get_disorder_category(double disorder);
void				print_disorder_info(t_stack *stack);

/* ************************************************************************** */
/*                          operations.c                                      */
/* ************************************************************************** */

// push
void				pa(t_stack *a, t_stack *b, t_opcounts *ops);
void				pb(t_stack *a, t_stack *b, t_opcounts *ops);

// rotate
void				ra(t_stack *a, t_opcounts *ops);
void				rb(t_stack *b, t_opcounts *ops);
void				rr(t_stack *a, t_stack *b, t_opcounts *ops);
void				rra(t_stack *a, t_opcounts *ops);

// revers rotate
void				rrb(t_stack *b, t_opcounts *ops);
void				rrr(t_stack *a, t_stack *b, t_opcounts *ops);

// swap
void				sa(t_stack *a, t_opcounts *ops);
void				sb(t_stack *b, t_opcounts *ops);
void				ss(t_stack *a, t_stack *b, t_opcounts *ops);

/* ************************************************************************** */
/*                          parse_*.c                                         */
/* ************************************************************************** */

// parse_arg.c
t_stack				*parse_arg(int argc, char **argv);

// parse_int.c
int					parse_sign(const char **s, long *sign);
int					parse_digits(const char **s, long *val, long sign);
int					parse_int_strict(const char *s, int *out);

// parse_split.c
char				**split_ws(const char *s);

// parse_strategy.c
t_strategy			parse_strategy(int argc, char **argv);
int					is_bench_mode(int argc, char **argv);

// parse_utils.c
int					is_space(char c);
int					is_known_flag(const char *s);
void				free_split(char **arr);
void				print_error(void);
int					check_duplicates(t_stack *st);

/* ************************************************************************** */
/*                            Print.c                                         */
/* ************************************************************************** */

void				bench_puts(const char *s);
void				ft_putnbr(int n);

/* ************************************************************************** */
/*                          SORT_*.c                                          */
/* ************************************************************************** */

// sort_adaptive.c
void				select_strategy(t_stack *a, t_stack *b, t_opcounts *ops,
						double disorder);
void				sort_adaptive(t_stack *a, t_stack *b, t_opcounts *ops);

// sort_complex.c
void				sort_complex(t_stack *a, t_stack *b, t_opcounts *ops);

// sort_medium.c
int					get_chunk_size(int size);
void				assign_indices(t_stack *a);
void				push_back_sorted(t_stack *a, t_stack *b, t_opcounts *ops);
void				sort_medium(t_stack *a, t_stack *b, t_opcounts *ops);

// sort_simple.c
void				push_min_to_b(t_stack *a, t_stack *b, t_opcounts *ops);
void				sort_simple(t_stack *a, t_stack *b, t_opcounts *ops);

// sort_simple_utils.c
void				sort_three(t_stack *a, t_opcounts *ops);
void				sort_five(t_stack *a, t_stack *b, t_opcounts *ops);
void				sort_four(t_stack *a, t_stack *b, t_opcounts *ops);

/* ************************************************************************** */
/*                          stack_utils*.c                                    */
/* ************************************************************************** */

// stack_utils1.c
t_stack				*stack_new(void);
void				stack_push(t_stack *stack, int value);
int					stack_pop(t_stack *stack);
int					stack_peek(t_stack *stack);
void				stack_free(t_stack *stack);

// stack_utils2.c
int					stack_get_at(t_stack *stack, int position);
int					stack_get_min(t_stack *stack);
int					stack_get_max(t_stack *stack);
int					stack_find_position(t_stack *stack, int value);
void				stack_print(t_stack *stack, char *name);

// stack_utils3.c
int					stack_is_empty(t_stack *stack);
int					stack_is_sorted(t_stack *stack);
int					stack_size(t_stack *stack);

#endif
