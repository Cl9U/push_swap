/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   opt_emit.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 16:07:37 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 16:07:45 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	norm_rot(int net, int size)
{
	if (size <= 1)
		return (0);
	net %= size;
	if (net < 0)
		net += size;
	if (net > size / 2)
		net -= size;
	return (net);
}

static void	put_n(t_opt *o, t_op op, int n)
{
	while (n-- > 0)
		o->out[o->m++] = (unsigned char)op;
}

static int	pair_count(int na, int nb)
{
	if (na > 0 && nb > 0)
	{
		if (na < nb)
			return (na);
		return (nb);
	}
	if (na < 0 && nb < 0)
	{
		if (na > nb)
			return (-na);
		return (-nb);
	}
	return (0);
}

void	opt_flush_seg(t_opt *o)
{
	int	na;
	int	nb;
	int	both;

	na = norm_rot(o->na, o->sa);
	nb = norm_rot(o->nb, o->sb);
	both = pair_count(na, nb);
	if (na > 0)
		put_n(o, RR, both);
	else
		put_n(o, RRR, both);
	if (na > 0)
		put_n(o, RA, na - both);
	else
		put_n(o, RRA, -na - both);
	if (nb > 0)
		put_n(o, RB, nb - both);
	else
		put_n(o, RRB, -nb - both);
	o->na = 0;
	o->nb = 0;
}
