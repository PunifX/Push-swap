#include "../include/bonus.h"

static int swap(t_stack *src)
{
    // With 0 or 1 elements there is nothing to swap
    if (src->size <= 1)
        return 0;
    // Name the two nodes we are swapping
    // Before: ... <-> last <-> first <-> second <-> third <-> ...
    t_node *first = src->head;
    t_node *second = src->head->next;

    // 1. first now points forward to third (the node after second)
    first->next = second->next;

    // 2. third now points back to first (instead of second)
    second->next->prev = first;

    // 3. second now points forward to first (second comes before first)
    second->next = first;

    // 4. second takes first's old "prev", so it points back to last
    second->prev = first->prev;

    // 5. last now points forward to second (instead of first)
    first->prev->next = second;

    // 6. first now points back to second
    first->prev = second;

    // After: ... <-> last <-> second <-> first <-> third <-> ...

    // second is now the top of the stack
    src->head = second;

    return 1;
}

void sa(t_stack *stack_a)
{
       swap(stack_a);
}

void sb(t_stack *stack_b)
{
        swap(stack_b);
}

void ss(t_stack *stack_a,t_stack *stack_b)
{
        if (swap(stack_a) && swap(stack_b))
            return ;
}