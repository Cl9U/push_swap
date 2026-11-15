/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 14:32:24 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/14 21:45:37 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*op_name(t_op op)
{
	static const char	*names[] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	return (names[op]);
}

void	exec_op(t_ctx *c, t_op op)
{
	if (op == SA || op == SS)
		op_swap(&c->stack_a);
	if (op == SB || op == SS)
		op_swap(&c->stack_b);
	if (op == PA)
		op_push(&c->stack_b, &c->stack_a);
	if (op == PB)
		op_push(&c->stack_a, &c->stack_b);
	if (op == RA || op == RR)
		op_rotate(&c->stack_a);
	if (op == RB || op == RR)
		op_rotate(&c->stack_b);
	if (op == RRA || op == RRR)
		op_rev_rotate(&c->stack_a);
	if (op == RRB || op == RRR)
		op_rev_rotate(&c->stack_b);
	c->count[op]++;
	ft_putendl_fd((char *)op_name(op), 1);
}
