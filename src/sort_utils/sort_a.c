/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_a.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:32:50 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/02 16:19:30 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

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

    i = 0;
    a_len = (size / 2);
    b_len = size - a_len;
    while (i < a_len)
    {
        pb(stack_a, stack_b, ops, 1);
        i++;
    }
    
    sort_a(stack_a, stack_b ,ops, b_len);
    sort_b(stack_a, stack_b ,ops, a_len);
    merge_a(stack_a, stack_b, ops, b_len , a_len);
}