#include "../../include/bonus.h"

int	ft_clearall(char **pointer, t_stack *stack_a)
{
	freeing_memory(pointer);
	stack_clear(stack_a);
	return (-1);
}
