/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 12:28:19 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/12 20:07:44 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_ctd(unsigned long n, unsigned long blen)
{
	int	dlen;

	dlen = 1;
	while (n >= blen)
	{
		n /= blen;
		dlen++;
	}
	return (dlen);
}

char	*ft_utoa(unsigned long value, const char *base, unsigned long blen)
{
	char			*str;
	int				dlen;
	unsigned long	n;

	n = value;
	dlen = ft_ctd(n, blen);
	str = malloc((dlen + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[dlen] = '\0';
	while (dlen > 0)
	{
		str[dlen - 1] = base[n % blen];
		n /= blen;
		dlen--;
	}
	return (str);
}
