#include "../../include/push_swap.h"

static int swap(t_stack *src)
{
    t_node *first;
    t_node *second;

    if (src->size <= 1)
        return (0);
    first = src->head;
    second = src->head->next;
    first->next = second->next;
    second->next->prev = first;
    second->next = first;
    second->prev = first->prev;
    first->prev->next = second;
    first->prev = second;
    src->head = second;
    return (1);
}

int sa(t_stack *stack_a, t_ops *ops, int nb_swaps)
{
    int i = 0;
    int res = 0;
    while (i < nb_swaps)
    {
        ft_printf("sa\n");
        res = swap(stack_a);
        ops->sa++;
        i++;
    }
    return (res);
}

int sb(t_stack *stack_b, t_ops *ops, int nb_swaps)
{
    int i = 0;
    int res = 0;
    while (i < nb_swaps)
    {
        ft_printf("sb\n");
        res = swap(stack_b);
        ops->sb++;
        i++;
    }
    return (res);
}

int ss(t_stack *stack_a,t_stack *stack_b, t_ops *ops, int nb_swaps)
{
    int i = 0;
    int res = 0;
    while (i < nb_swaps)
    {
        if (swap(stack_a) && swap(stack_b))
        {
            ft_printf("ss\n");
            ops->ss++;
            res = 1;
        }
        i++;
    }
    return (res);
}