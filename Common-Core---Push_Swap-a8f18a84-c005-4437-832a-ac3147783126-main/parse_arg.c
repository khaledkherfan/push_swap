/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_arg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:29:27 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:29:41 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	validate_arg(char *arg, t_stack *stack)
{
	if (!arg || arg[0] == '\0')
	{
		stack_free(stack);
		print_error();
	}
	if (arg[0] == '-' && arg[1] == '-')
	{
		stack_free(stack);
		print_error();
	}
}

static void	process_tokens(char **parts, t_stack *stack)
{
	int	j;
	int	value;

	j = 0;
	while (parts[j])
	{
		if (!parse_int_strict(parts[j], &value))
		{
			free_split(parts);
			stack_free(stack);
			print_error();
		}
		stack_push(stack, value);
		j++;
	}
}

static void	process_arg(char *arg, t_stack *stack)
{
	char	**parts;

	validate_arg(arg, stack);
	parts = split_ws(arg);
	if (!parts || !parts[0])
	{
		free_split(parts);
		stack_free(stack);
		print_error();
	}
	process_tokens(parts, stack);
	free_split(parts);
}

t_stack	*parse_arg(int argc, char **argv)
{
	t_stack	*stack;
	int		i;

	if (argc < 2)
		return (NULL);
	stack = stack_new();
	if (!stack)
		print_error();
	i = argc - 1;
	while (i >= 1)
	{
		if (is_known_flag(argv[i]))
		{
			i--;
			continue ;
		}
		process_arg(argv[i], stack);
		i--;
	}
	if (check_duplicates(stack))
	{
		stack_free(stack);
		print_error();
	}
	return (stack);
}
