/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 15:37:48 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 15:37:51 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_op	rev_op(t_op op)
{
	if (op == RA)
		return (RRA);
	return (RRB);
}

void	rotate_stack(t_ctx *context, int pos, int size, t_op fwd)
{
	int	i;

	if (pos <= size / 2)
	{
		i = 0;
		while (i++ < pos)
			exec_op(context, fwd);
	}
	else
	{
		i = pos;
		while (i++ < size)
			exec_op(context, rev_op(fwd));
	}
}

static int	target_rank(t_stack *stack, int index)
{
	int	succ;
	int	min;

	succ = INT_MAX;
	min = INT_MAX;
	while (stack)
	{
		if (stack->index < min)
			min = stack->index;
		if (stack->index > index && stack->index < succ)
			succ = stack->index;
		stack = stack->next;
	}
	if (succ != INT_MAX)
		return (succ);
	return (min);
}

int	succ_pos(t_stack *stack, int index)
{
	int	target;
	int	pos;

	target = target_rank(stack, index);
	pos = 0;
	while (stack->index != target)
	{
		stack = stack->next;
		pos++;
	}
	return (pos);
}
