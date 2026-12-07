#include "../../include/push_swap.h"

int	ft_putchar(char Char, int fd)
{
	int	size;

	size = write(fd, &Char, 1);
	return (size);
}
