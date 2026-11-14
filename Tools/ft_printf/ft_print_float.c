#include "libft.h"

int	ft_print_float(va_list *args, int fd)
{
	int		ret;
	char	*num;

	num = ft_dtoa(va_arg(*args, double), 6);
	if (!num)
		return (-1);
	ret = ft_write_all(fd, num, ft_strlen(num));
	free(num);
	return (ret);
}
