/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 18:57:29 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/15 18:57:36 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	min_pos(t_stack *stack)
{
	int	pos;
	int	best;
	int	min;

	pos = 0;
	best = 0;
	min = stack->value;
	while (stack)
	{
		if (stack->value < min)
		{
			min = stack->value;
			best = pos;
		}
		pos++;
		stack = stack->next;
	}
	return (best);
}

static void	bring_to_top(t_ctx *context, int pos, int size)
{
	int	i;

	if (pos <= size / 2)
	{
		i = 0;
		while (i++ < pos)
			exec_op(context, RA);
	}
	else
	{
		i = pos;
		while (i++ < size)
			exec_op(context, RRA);
	}
}

void	sort_simple(t_ctx *context)
{
	int	size;

	size = stack_size(context->stack_a);
	while (size > 1)
	{
		bring_to_top(context, min_pos(context->stack_a), size);
		exec_op(context, PB);
		size--;
	}
	while (context->stack_b)
		exec_op(context, PA);
}
