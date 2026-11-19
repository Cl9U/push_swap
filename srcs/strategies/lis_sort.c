/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 15:37:04 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 15:37:06 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_out(t_stack *stack)
{
	int	n;

	n = 0;
	while (stack)
	{
		if (!stack->keep)
			n++;
		stack = stack->next;
	}
	return (n);
}

static void	insert_b(t_ctx *context)
{
	if (context->stack_b)
		rotate_stack(context, succ_pos(context->stack_b,
				context->stack_a->index), stack_size(context->stack_b), RB);
	exec_op(context, PB);
}

static void	insert_a(t_ctx *context)
{
	rotate_stack(context, succ_pos(context->stack_a,
			context->stack_b->index), stack_size(context->stack_a), RA);
	exec_op(context, PA);
}

static void	push_out(t_ctx *context)
{
	int	left;

	left = count_out(context->stack_a);
	while (left > 0)
	{
		if (context->stack_a->keep)
			exec_op(context, RA);
		else
		{
			insert_b(context);
			left--;
		}
	}
}

void	sort_lis(t_ctx *context)
{
	if (!mark_lis(context->stack_a, stack_size(context->stack_a)))
	{
		sort_simple(context);
		return ;
	}
	push_out(context);
	if (context->stack_b)
		rotate_stack(context, succ_pos(context->stack_b, -1),
			stack_size(context->stack_b), RB);
	while (context->stack_b)
		insert_a(context);
	rotate_stack(context, succ_pos(context->stack_a, -1),
		stack_size(context->stack_a), RA);
}
