/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   optimize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 16:08:23 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 16:08:32 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	cancels(int a, int b)
{
	if ((a == PA && b == PB) || (a == PB && b == PA))
		return (1);
	return (a == b && (a == SA || a == SB || a == SS));
}

static int	cancel_pass(unsigned char *ops, int n)
{
	int	m;
	int	i;

	m = 0;
	i = 0;
	while (i < n)
	{
		if (m > 0 && cancels(ops[m - 1], ops[i]))
			m--;
		else if (m > 0 && ((ops[m - 1] == SA && ops[i] == SB)
				|| (ops[m - 1] == SB && ops[i] == SA)))
			ops[m - 1] = SS;
		else
			ops[m++] = ops[i];
		i++;
	}
	return (m);
}

void	optimize_ops(t_ctx *context)
{
	unsigned char	*tmp;
	int				prev;

	tmp = malloc(context->ops_len + 1);
	if (!tmp)
		return ;
	prev = -1;
	while (prev != context->ops_len)
	{
		prev = context->ops_len;
		context->ops_len = opt_reduce(context, tmp);
		ft_memcpy(context->ops, tmp, context->ops_len);
		context->ops_len = cancel_pass(context->ops, context->ops_len);
	}
	free(tmp);
}
