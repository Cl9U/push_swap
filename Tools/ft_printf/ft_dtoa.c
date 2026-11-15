/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dtoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 14:45:10 by sfaraji           #+#    #+#             */
/*   Updated: 2026/11/15 18:55:22 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static unsigned long	ft_scale(int dec)
{
	unsigned long	scale;

	scale = 1;
	while (dec-- > 0)
		scale *= 10;
	return (scale);
}

static char	*ft_frac(unsigned long fp, int dec)
{
	char	*str;

	str = malloc(dec + 1);
	if (!str)
		return (NULL);
	str[dec] = '\0';
	while (dec > 0)
	{
		str[--dec] = (fp % 10) + '0';
		fp /= 10;
	}
	return (str);
}

static char	*ft_build(int neg, char *ip, char *fp)
{
	char	*res;
	size_t	len;

	res = NULL;
	if (ip && fp)
		res = malloc(neg + ft_strlen(ip) + ft_strlen(fp) + 2);
	if (res)
	{
		len = 0;
		if (neg)
			res[len++] = '-';
		len += ft_strlcpy(res + len, ip, ft_strlen(ip) + 1);
		if (*fp)
			res[len++] = '.';
		ft_strlcpy(res + len, fp, ft_strlen(fp) + 1);
	}
	free(ip);
	free(fp);
	return (res);
}

char	*ft_dtoa(double n, int dec)
{
	unsigned long	r;
	unsigned long	scale;
	char			*ip;
	char			*fp;
	int				neg;

	neg = (n < 0);
	if (neg)
		n = -n;
	scale = ft_scale(dec);
	r = (unsigned long)(n * scale + 0.5);
	ip = ft_utoa(r / scale, "0123456789", 10);
	fp = ft_frac(r % scale, dec);
	return (ft_build(neg, ip, fp));
}
