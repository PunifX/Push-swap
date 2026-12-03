#include "../../include/push_swap.h"

void	stack_setup(t_stack *stack)
{
	if (!stack)
		return ;
	stack->head = NULL;
	stack->size = 0;
}