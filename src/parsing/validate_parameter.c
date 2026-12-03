#include "../../include/push_swap.h"

int	ft_validate_param(char *content)
{
	if (!(ft_strcmp(content, "--simple")) || !(ft_strcmp(content, "--adaptive"))
		|| !(ft_strcmp(content, "--medium")) || !(ft_strcmp(content, "--complex"))
		|| !(ft_strcmp(content, "--bench")))
			return (1);
	else
		return (0);

}
