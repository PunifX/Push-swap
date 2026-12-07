#include "../../include/push_swap.h"

int	ft_putstr(char *String, int fd)
{
	int		count;
	int		size;
	size_t	index;

	count = 0;
	index = 0;
	size = 0;
	if (!String)
	{
		count = ft_putstr("(null)", fd);
		return (count);
	}
	while (String[index])
	{
		count = ft_putchar(String[index], fd);
		if (count == -1)
			return (-1);
		size += count;
		index++;
	}
	return (size);
}
