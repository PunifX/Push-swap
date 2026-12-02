#include "../../include/push_swap.h"

void    stack_clear(t_stack *stack)
{
    t_node *nd;

    if (!stack || !stack->size)
        return;
    while(stack->size)
    {
        nd = stack->head->next;
        free(stack->head);
        stack->head = nd;
        stack->size--;
    }
    stack->head = NULL;
}