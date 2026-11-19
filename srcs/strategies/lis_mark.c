/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis_mark.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 15:36:35 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/18 15:36:39 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	fill_lengths(int *rank, int *len, int *prev, int n)
{
	int	i;
	int	j;

	i = 0;
	while (i < n)
	{
		len[i] = 1;
		prev[i] = -1;
		j = 0;
		while (j < i)
		{
			if (rank[j] < rank[i] && len[j] + 1 > len[i])
			{
				len[i] = len[j] + 1;
				prev[i] = j;
			}
			j++;
		}
		i++;
	}
}

static void	flag_best(int *flags, int *len, int *prev, int n)
{
	int	best;
	int	i;

	best = 0;
	i = 0;
	while (i < n)
	{
		if (len[i] > len[best])
			best = i;
		flags[i++] = 0;
	}
	while (best >= 0)
	{
		flags[best] = 1;
		best = prev[best];
	}
}

int	mark_lis(t_stack *stack, int size)
{
	t_stack	*node;
	int		*mem;
	int		i;

	mem = malloc(sizeof(int) * size * 3);
	if (!mem)
		return (0);
	node = stack;
	i = 0;
	while (node)
	{
		mem[i++] = node->index;
		node = node->next;
	}
	fill_lengths(mem, mem + size, mem + 2 * size, size);
	flag_best(mem, mem + size, mem + 2 * size, size);
	i = 0;
	while (stack)
	{
		stack->keep = mem[i++];
		stack = stack->next;
	}
	free(mem);
	return (1);
}
