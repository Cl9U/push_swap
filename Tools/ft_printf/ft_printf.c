/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sfaraji <sfaraji@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 12:29:56 by sfaraji           #+#    #+#             */
/*   Updated: 2026/10/31 17:52:25 by sfaraji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_step(const char *format, t_pf *pf, va_list *args)
{
	t_conv	conv;
	int		ret;

	if (format[pf->i] != '%')
		return (ft_printchar_count(pf->fd, format[pf->i++]));
	if (!format[pf->i + 1])
	{
		ret = -1;
		if (pf->bad)
			ret = ft_printchar_count(pf->fd, '%');
		pf->i++;
		return (ret);
	}
	conv = ft_parse(format[pf->i + 1]);
	if (conv)
		ret = conv(args, pf->fd);
	else
	{
		pf->bad = 1;
		ret = ft_write_all(pf->fd, format + pf->i, 2);
	}
	pf->i += 2;
	return (ret);
}

static int	ft_vdprintf(int fd, const char *format, va_list *args)
{
	t_pf	pf;
	int		count;
	int		ret;

	if (!format)
		return (-1);
	pf.fd = fd;
	pf.i = 0;
	pf.bad = 0;
	count = 0;
	while (format[pf.i])
	{
		ret = ft_step(format, &pf, args);
		if (ret < 0)
			return (-1);
		count += ret;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = ft_vdprintf(1, format, &args);
	va_end(args);
	return (ret);
}

int	ft_dprintf(int fd, const char *format, ...)
{
	va_list	args;
	int		ret;

	va_start(args, format);
	ret = ft_vdprintf(fd, format, &args);
	va_end(args);
	return (ret);
}
