/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 15:48:37 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/15 23:18:18 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include <limits.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/*--------| Stack Struct |--------*/

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

/*-------| Strategy Enum |-------*/

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strategy;

/*---------| Strategy |---------*/

typedef struct s_flags
{
	int	strategy;
	int	bench;
}	t_flags;

/*------| Operation Struct |------*/

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}	t_op;

typedef struct s_ctx
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	int		count[11];
}	t_ctx;

/*-----| Operation Function |-----*/

void	op_swap(t_stack **stack);
void	op_push(t_stack **from, t_stack **to);
void	op_rotate(t_stack **stack);
void	op_rev_rotate(t_stack **stack);
void	exec_op(t_ctx *context, t_op op);

/*----------| Function |----------*/

int		parse_args(int ac, char **av, t_stack **stack);
int		parse_flags(int ac, char **av, t_flags *flag);
void	free_split(char **tokens);
t_stack	*stack_new(int value);
void	stack_add_front(t_stack **stack, t_stack *node);
void	stack_add_back(t_stack **stack, t_stack *node);
void	stack_clear(t_stack **stack);
double	compute_disorder(t_stack *stack_a);

/*----------| Stack Check |----------*/

void	engine_run(t_ctx *context, t_flags *flag);
void	sort_simple(t_ctx *context);
int		stack_size(t_stack *stack);
int		is_sorted(t_stack *stack);


void	assign_rank(t_stack *stack);

void	sort_complex(t_ctx *context);
#endif