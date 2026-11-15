/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 14:32:22 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/15 23:16:45 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	engine_run(t_ctx *context, t_flags *flag)
{
	if (is_sorted(context->stack_a))
		return ;
	assign_rank(context->stack_a);
	if (flag->strategy == SIMPLE)
		sort_simple(context);
	else
		sort_complex(context);
}
