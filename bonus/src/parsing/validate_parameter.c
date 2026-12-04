#include "../../include/bonus.h"

int	ft_validate_param(char *content)
{
	if (!(ft_strcmp(content, "--simple"))
		|| !(ft_strcmp(content, "--adaptive"))
		|| !(ft_strcmp(content, "--medium"))
		|| !(ft_strcmp(content, "--complex"))
		|| !(ft_strcmp(content, "--bench")))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	else
		return (0);
}
