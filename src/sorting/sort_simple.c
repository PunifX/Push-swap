/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:25:00 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 15:14:33 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/push_swap.h"

int insertion_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
    int res;
    if (stack_a->size <= 3)
        return (sort_three(stack_a, ops));
    else{
        pb(stack_a, stack_b, ops, 2);
    }
    while (stack_a->size > 3)
    {
        int target_idx = find_target_index(stack_b, stack_a->head->value);
        if (target_idx <= stack_b->size / 2)
            rb(stack_b, ops, target_idx);
        if (target_idx > stack_b->size / 2)
            rrb(stack_b, ops, stack_b->size - target_idx);
        
        pb(stack_a, stack_b, ops, 1);
    }
    if (stack_a->size <= 3)
        res =  (sort_three(stack_a, ops));
    while (stack_b->size > 0)
    {
        int target_idx = find_target_index_stack_a(stack_a, stack_b->head->value);
        if (target_idx <= stack_a->size / 2)
            ra(stack_a, ops, target_idx);
        if (target_idx > stack_a->size / 2)
            rra(stack_a, ops, stack_a->size - target_idx);
        
        pa(stack_b, stack_a, ops, 1);
    }
    int min_idx = find_smallest_value_stack_a(stack_a);
    if (min_idx <= stack_a->size / 2)
        ra(stack_a, ops, min_idx);
    if (min_idx > stack_a->size / 2)
        rra(stack_a, ops, stack_a->size - min_idx);
    return (1);
}
