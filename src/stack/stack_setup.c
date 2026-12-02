#include "../../include/push_swap.h"

void	stack_setup(t_stack *stack)
{
	if (!stack)
		return ;
	stack->head = NULL;
	stack->size = 0;
}

void	ops_setup(t_ops *ops)
{
	ops->pa = 0;
	ops->pb = 0;
	ops->ra = 0;
	ops->rb = 0;
	ops->rr = 0;
	ops->rra = 0;
	ops->rrb = 0;
	ops->rrr = 0;
	ops->sa = 0;
	ops->ss = 0;
	ops->sb = 0;
}