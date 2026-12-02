#include "../include/bonus.h"

void    ft_setup(t_stack *stack)
{
    if (!stack)
        return ;
    stack->head = NULL;
    stack->size = 0;
}