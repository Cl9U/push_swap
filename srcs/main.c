/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 18:57:53 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/15 23:11:21 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	print_error(void)
{
	return (write(2, "Error\n", 6), 1);
}

static void	print_stack(t_stack *stack)
{
	while (stack)
	{
		ft_printf("%d ", stack->value);
		stack = stack->next;
	}
	ft_printf("\n");
}

int	main(int ac, char **av)
{
	t_ctx	context;
	t_flags	flags;

	if (ac < 2)
		return (0);
	if (parse_flags(ac, av, &flags) < 0)
		return (print_error());
	ft_bzero(&context, sizeof(context));
	if (!parse_args(ac, av, &context.stack_a))
		return (print_error());
	engine_run(&context, &flags);
	print_stack(context.stack_a);
	stack_clear(&context.stack_a);
	stack_clear(&context.stack_b);
	return (0);
}
