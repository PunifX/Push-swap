/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_a.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:32:50 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:34:50 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static void sort_top3_a(t_stack *stack_a, t_ops *ops)
{
    if (stack_a->head->value > stack_a->head->next->value)
        sa(stack_a, ops, 1);
    if (stack_a->head->next->value > stack_a->head->next->next->value)
    {
        ra(stack_a, ops, 1);
        sa(stack_a, ops, 1);
        rra(stack_a, ops, 1);
    }
    if (stack_a->head->value > stack_a->head->next->value)
        sa(stack_a, ops, 1);
}

void sort_a(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int size)
{
    int a_len;
    int b_len;
    int i;
    if (!stack_a || size < 2)
        return ;
    if (size == 2)
    {
        if (stack_a->head->value > stack_a->head->next->value)
            sa(stack_a, ops, 1);
        return ;
    }
    if (size == 3)
    {
        sort_top3_a(stack_a, ops);
        return ;
    }

    i = 0;
    b_len = (size / 3); // pushed to stack b
    a_len = size - b_len; // stays in stack a
    while (i < b_len)
    {
        pb(stack_a, stack_b, ops, 1);
        i++;
    }
    
    sort_a(stack_a, stack_b ,ops, a_len);
    sort_b(stack_a, stack_b ,ops, b_len);
    merge_a(stack_a, stack_b, ops, a_len , b_len);
}