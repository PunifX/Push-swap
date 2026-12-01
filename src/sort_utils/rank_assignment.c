#include "push_swap.h"

void    rank_assign(t_stack *stack_a)
{
    t_node *copy;
    t_node *head;
    int i;
    int j;
    int rank;

    i = 0;
    head = stack_a->head;
    while(i < stack_a->size)
    {
        j = 0;
        rank = 0;
        copy = stack_a->head;
        while(j < stack_a->size)
        {
            if (stack_a->head->value > copy->value)
                rank++;
            copy = copy->next;
            j++;
        }
        stack_a->head->rank = rank;
        stack_a->head = stack_a->head->next;
        i++;
    }
}