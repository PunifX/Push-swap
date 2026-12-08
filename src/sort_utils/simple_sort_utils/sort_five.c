/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_five.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:57:44 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/08 18:05:42 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void sort_five(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
    int size;
    int i;
    
    i = 0;
    rank_assign(stack_a);
    size = stack_a->size;
    while (i < size - 3)
    {
        if (stack_a->head->rank < size - 3)
        {
            pb(stack_a, stack_b, ops, 1);
            i++;
        }
        ra(stack_a, ops, 1);
    }
    sort_three(stack_a, ops);
    if (stack_b->head->value < stack_b->head->next->value)
        rb(stack_b, ops, 1);
    while(stack_b->size)
    {
        pa(stack_b, stack_a, ops, 1);
    }
}