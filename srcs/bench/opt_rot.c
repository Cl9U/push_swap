/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   opt_rot.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 16:08:07 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 16:08:10 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	acc_rot(t_opt *o, t_op op)
{
	if (op < RA)
		return (0);
	if (op == RA || op == RR)
		o->na++;
	if (op == RRA || op == RRR)
		o->na--;
	if (op == RB || op == RR)
		o->nb++;
	if (op == RRB || op == RRR)
		o->nb--;
	return (1);
}

static void	track_push(t_opt *o, t_op op)
{
	if (op == PA && o->sb > 0)
	{
		o->sb--;
		o->sa++;
	}
	if (op == PB && o->sa > 0)
	{
		o->sa--;
		o->sb++;
	}
}

int	opt_reduce(t_ctx *context, unsigned char *out)
{
	t_opt	o;
	int		i;

	o.out = out;
	o.m = 0;
	o.na = 0;
	o.nb = 0;
	o.sa = context->total;
	o.sb = 0;
	i = 0;
	while (i < context->ops_len)
	{
		if (!acc_rot(&o, context->ops[i]))
		{
			opt_flush_seg(&o);
			out[o.m++] = context->ops[i];
			track_push(&o, context->ops[i]);
		}
		i++;
	}
	opt_flush_seg(&o);
	return (o.m);
}
