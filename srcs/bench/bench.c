/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 20:44:48 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 16:08:44 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static const char	*strategy_name(t_flags *flag)
{
	static const char	*names[] = {"Adaptive", "Simple", "Medium",
		"Complex"};

	return (names[flag->strategy]);
}

static const char	*complexity(int strategy)
{
	if (strategy == SIMPLE)
		return ("O(n^2)");
	if (strategy == MEDIUM)
		return ("O(n\xe2\x88\x9a" "n)");
	return ("O(n log n)");
}

static void	print_counts(t_ctx *context, int from, int to)
{
	ft_dprintf(2, "[bench]");
	while (from < to)
	{
		ft_dprintf(2, " %s: %d", op_name(from), context->count[from]);
		from++;
	}
	ft_dprintf(2, "\n");
}

void	print_bench(t_ctx *context, t_flags *flag, double disorder)
{
	char	*pct;
	int		total;
	int		i;

	pct = ft_dtoa(disorder * 100, 2);
	ft_dprintf(2, "[bench] disorder: %s%%\n", pct);
	free(pct);
	ft_dprintf(2, "[bench] strategy: %s / %s\n",
		strategy_name(flag), complexity(context->used));
	total = 0;
	i = 0;
	while (i < 11)
		total += context->count[i++];
	ft_dprintf(2, "[bench] total_ops: %d\n", total);
	print_counts(context, SA, PB + 1);
	print_counts(context, RA, RRR + 1);
}
