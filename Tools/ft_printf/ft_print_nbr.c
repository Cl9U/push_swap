/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 09:55:11 by sfaraji           #+#    #+#             */
/*   Updated: 2026/10/31 17:50:02 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_print_nbr(va_list *args, int fd)
{
	int		ret;
	char	*num;

	num = ft_itoa(va_arg(*args, int));
	if (!num)
		return (-1);
	ret = ft_write_all(fd, num, ft_strlen(num));
	free(num);
	return (ret);
}
