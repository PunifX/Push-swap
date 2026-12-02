#include "../../include/push_swap.h"

static int push(t_stack *src, t_stack *dst)
{
    // Example src: ["9", "-12", "1", "99", "0", "6"]  (9 is the head)

    // Invalid pointers, empty src, or nothing to push
    if (!src || !dst || src->size < 1)
        return (0);

    // Stop when nb_push nodes were moved
    // Keep a pointer to the node we are going to move
    t_node *a_top = src->head;
    // ---- Step 1: detach a_top from src ----
    if (src->size == 1)
        src->head = NULL;       // it was the only node, src becomes empty
    else
    {
        // The last node skips a_top and points to the new head
        src->head->prev->next = src->head->next; // 6 -> -12
        // The new head points back to the last node
        src->head->next->prev = src->head->prev; // -12 -> 6
        // The second node becomes the new head
        src->head = src->head->next;
    }
    src->size--;
    // ---- Step 2: insert a_top at the top of dst ----
    // Case A: dst is empty, a_top becomes its only node
    if (!dst->head || dst->size < 1)
    {
        dst->head = a_top;
        a_top->next = a_top;    // a single node points to itself
        a_top->prev = a_top;    // in both directions (circular)
    }
    // Case B: dst already has nodes, insert a_top before the current head
    else
    {
        t_node *last_node = dst->head->prev; // last node of dst
        last_node->next = a_top;    // last node points forward to a_top
        a_top->prev = last_node;    // a_top points back to the last node
        a_top->next = dst->head;    // a_top points forward to the old head
        dst->head->prev = a_top;    // old head points back to a_top
        dst->head = a_top;          // a_top is now the top of dst
    }
    dst->size++;    // one more node in dst (same in both cases)
    return (1);
}

int pa(t_stack *stack_b, t_stack *stack_a, t_ops *ops, int nb_pushs)
{
    int i = 0;
    int res = 0;
    while (i < nb_pushs)
    {
        ft_printf("pa\n");
        res = push(stack_b, stack_a);
        ops->pa++;
        i++;
    }
    return (res);
}

int pb(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_pushs)
{
    int i = 0;
    int res = 0;
    while (i < nb_pushs)
    {
        ft_printf("pb\n");
        res = push(stack_a, stack_b);
        ops->pb++;
        i++;
    }
    return (res);
}