/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_b.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:32:38 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:34:54 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static void sort_top3_b(t_stack *stack_b, t_ops *ops)
{
    if (stack_b->head->value > stack_b->head->next->value)
        sb(stack_b, ops, 1);
    if (stack_b->head->next->value > stack_b->head->next->next->value)
    {
        rb(stack_b, ops, 1);
        sb(stack_b, ops, 1);
        rrb(stack_b, ops, 1);
    }
    if (stack_b->head->value > stack_b->head->next->value)
        sb(stack_b, ops, 1);
}

void sort_b(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int size)
{
    int a_len;
    int b_len;
    int i;
    if (!stack_b || size < 2)
        return ;
    if (size == 2)
    {
        if (stack_b->head->value > stack_b->head->next->value)
            sb(stack_b, ops, 1);
        return ;
    }
    if (size == 3)
    {
        sort_top3_b(stack_b, ops);
        return ;
    }
    i = 0;
    a_len = (size / 3); // pushed to stack a
    b_len = size - a_len; // stays in stack b
    while (i < a_len)
    {
        pa(stack_b, stack_a, ops, 1);
        i++;
    }
    
    sort_a(stack_a, stack_b , ops, a_len);
    sort_b(stack_a, stack_b , ops, b_len);
    merge_b(stack_a, stack_b, ops, a_len , b_len);
}