/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 23:17:43 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 15:35:55 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	quick_b(t_ctx *context, int lo, int k);

static int	split_a(t_ctx *context, int mid, int k)
{
	int	rot;

	rot = 0;
	while (k-- > 0)
	{
		if (context->stack_a->index < mid)
			exec_op(context, PB);
		else
		{
			exec_op(context, RA);
			rot++;
		}
	}
	return (rot);
}

static int	split_b(t_ctx *context, int mid, int k)
{
	int	rot;

	rot = 0;
	while (k-- > 0)
	{
		if (context->stack_b->index >= mid)
			exec_op(context, PA);
		else
		{
			exec_op(context, RB);
			rot++;
		}
	}
	return (rot);
}

static void	quick_a(t_ctx *context, int lo, int k)
{
	int	mid;
	int	rot;
	int	whole;

	if (k <= 3)
	{
		small_a(context, k);
		return ;
	}
	mid = lo + k / 2;
	whole = (k == stack_size(context->stack_a));
	rot = split_a(context, mid, k);
	while (!whole && rot-- > 0)
		exec_op(context, RRA);
	quick_a(context, mid, k - k / 2);
	quick_b(context, lo, k / 2);
}

static void	quick_b(t_ctx *context, int lo, int k)
{
	int	mid;
	int	rot;
	int	whole;

	if (k <= 3)
	{
		small_b(context, k);
		return ;
	}
	mid = lo + k / 2;
	whole = (k == stack_size(context->stack_b));
	rot = split_b(context, mid, k);
	while (!whole && rot-- > 0)
		exec_op(context, RRB);
	quick_a(context, mid, k - k / 2);
	quick_b(context, lo, k / 2);
}

void	sort_complex(t_ctx *context)
{
	quick_a(context, 0, stack_size(context->stack_a));
}
