/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 20:51:17 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 15:38:27 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	pattern(int x, int y, int z)
{
	int	rx;
	int	ry;

	rx = (x > y) + (x > z);
	ry = (y > x) + (y > z);
	return (rx * 3 + ry);
}

static void	play(t_ctx *context, const int *ops)
{
	while (*ops != OP_END)
		exec_op(context, (t_op) * ops++);
}

void	small_a(t_ctx *context, int k)
{
	static const int	tab[9][6] = {{OP_END}, {OP_END},
	{PB, SA, PA, OP_END}, {SA, OP_END}, {OP_END},
	{PB, SA, PA, SA, OP_END}, {SA, PB, SA, PA, OP_END},
	{SA, PB, SA, PA, SA, OP_END}, {OP_END}};
	t_stack				*s;

	s = context->stack_a;
	if (k == 2 && s->index > s->next->index)
		exec_op(context, SA);
	if (k == 3)
		play(context, tab[pattern(s->index, s->next->index,
				s->next->next->index)]);
}

void	small_b(t_ctx *context, int k)
{
	static const int	tab[9][7] = {{OP_END}, {SB, PA, SB, PA, SA, PA, OP_END},
	{SB, PA, SB, PA, PA, OP_END}, {PA, SB, PA, SA, PA, OP_END}, {OP_END},
	{SB, PA, PA, PA, OP_END}, {PA, SB, PA, PA, OP_END},
	{PA, PA, PA, OP_END}, {OP_END}};
	t_stack				*s;

	s = context->stack_b;
	if (k == 1)
		exec_op(context, PA);
	if (k == 2 && s->index < s->next->index)
		exec_op(context, SB);
	if (k == 2)
	{
		exec_op(context, PA);
		exec_op(context, PA);
	}
	if (k == 3)
		play(context, tab[pattern(s->index, s->next->index,
				s->next->next->index)]);
}
