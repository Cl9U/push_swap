/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 15:23:55 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/14 15:10:03 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	print_error(void)
{
	return (write(2, "Error\n", 6), 1);
}

static void	print_stack(t_stack *s)
{
	while (s)
	{
		ft_printf("%d ", s->value);
		s = s->next;
	}
	ft_printf("\n");
}

int	main(int ac, char **av)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	t_flags	flags;
	double	disorder;

	if (ac < 2)
		return (0);
	if (parse_flags(ac, av, &flags) < 0)
		return (print_error());
	stack_a = NULL;
	stack_b = NULL;
	if (!parse_args(ac, av, &stack_a))
		return (print_error());
	if (!stack_a)
		return (0);
	
	ft_printf("%f\n%f\n", disorder = compute_disorder(stack_a), 100.45);
	print_stack(stack_a);
	stack_clear(&stack_a);
	stack_clear(&stack_b);
	return (0);
}
