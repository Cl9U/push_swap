/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:59:13 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/14 14:07:07 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(char *s)
{
	return (s[0] == '-' && s[1] == '-');
}

static int	set_flag(char *s, t_flags *f)
{
	if (!ft_strncmp(s, "--bench", 8))
		f->bench = 1;
	else if (!ft_strncmp(s, "--simple", 9))
		f->strategy = SIMPLE;
	else if (!ft_strncmp(s, "--medium", 9))
		f->strategy = MEDIUM;
	else if (!ft_strncmp(s, "--complex", 10))
		f->strategy = COMPLEX;
	else if (!ft_strncmp(s, "--adaptive", 11))
		f->strategy = ADAPTIVE;
	else
		return (0);
	return (1);
}

int	parse_flags(int ac, char **av, t_flags *f)
{
	int	i;

	f->strategy = ADAPTIVE;
	f->bench = 0;
	i = 1;
	while (i < ac)
	{
		if (is_flag(av[i]) && !set_flag(av[i], f))
			return (-1);
		i++;
	}
	return (i);
}
