/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:44:02 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/14 14:06:31 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	to_int(char *s, int *out)
{
	long	n;
	int		sign;

	sign = 1;
	n = 0;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	if (!*s)
		return (0);
	while (*s)
	{
		if (!ft_isdigit(*s))
			return (0);
		n = n * 10 + (*s++ - '0');
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			return (0);
	}
	*out = (int)(n * sign);
	return (1);
}

static int	has_duplicate(t_stack *stack, int value)
{
	while (stack)
	{
		if (stack->value == value)
			return (1);
		stack = stack->next;
	}
	return (0);
}

static int	add_number(t_stack **stack, char *s)
{
	t_stack	*node;
	int		value;

	if (!to_int(s, &value) || has_duplicate(*stack, value))
		return (0);
	node = stack_new(value);
	if (!node)
		return (0);
	stack_add_back(stack, node);
	return (1);
}

static int	add_tokens(t_stack **stack, char **tokens)
{
	int	j;

	if (!tokens || !tokens[0])
		return (0);
	j = 0;
	while (tokens[j])
	{
		if (!add_number(stack, tokens[j]))
			return (0);
		j++;
	}
	return (1);
}

int	parse_args(int ac, char **av, t_stack **stack)

{
	char	**tokens;
	int		i;

	i = 1;
	while (i < ac)
	{
		if (!(av[i][0] == '-' && av[i][1] == '-'))
		{
			tokens = ft_split(av[i], ' ');
			if (!add_tokens(stack, tokens))
			{
				free_split(tokens);
				stack_clear(stack);
				return (0);
			}
			free_split(tokens);
		}
		i++;
	}
	return (1);
}
