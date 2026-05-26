/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkharfan <kkharfan@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 19:26:38 by kkharfan          #+#    #+#             */
/*   Updated: 2026/01/12 19:27:23 by kkharfan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_sign(const char **s, long *sign)
{
	if (**s == '+' || **s == '-')
	{
		if (**s == '-')
			*sign = -1;
		(*s)++;
	}
	if (**s < '0' || **s > '9')
		return (0);
	return (1);
}

int	parse_digits(const char **s, long *val, long sign)
{
	while (**s >= '0' && **s <= '9')
	{
		*val = *val * 10 + (**s - '0');
		if (sign * (*val) > INT_MAX || sign * (*val) < INT_MIN)
			return (0);
		(*s)++;
	}
	return (1);
}

int	parse_int_strict(const char *s, int *out)
{
	long	sign;
	long	val;

	sign = 1;
	val = 0;
	if (!s)
		return (0);
	while (*s && is_space(*s))
		s++;
	if (*s == '\0')
		return (0);
	if (!parse_sign(&s, &sign))
		return (0);
	if (!parse_digits(&s, &val, sign))
		return (0);
	while (*s && is_space(*s))
		s++;
	if (*s != '\0')
		return (0);
	*out = (int)(sign * val);
	return (1);
}
