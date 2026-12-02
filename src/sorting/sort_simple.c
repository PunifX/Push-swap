/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:25:00 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/02 15:02:38 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"


static void handle_ops(t_stack *stack, t_ops *ops, int target_idx, t_rot *rot)
{
    if (target_idx <= stack->size / 2)
        rot->rotate(stack, ops, target_idx);
    if (target_idx > stack->size / 2)
        rot->rev_rotate(stack, ops, stack->size - target_idx);  
}

static void is_stack_a_size_3(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
    if (stack_a->size <= 3)
    {
        sort_three(stack_a, ops);
        return ;
    }
    pb(stack_a, stack_b, ops, 2);
}

static void push_to_b(t_stack *stack_a, t_stack *stack_b, t_ops *ops, t_rot *rot)
{
    int target_idx;
    
    rot->rotate = rb;
    rot->rev_rotate = rrb;
    while (stack_a->size > 3)
    {
        target_idx = find_target_index_stack_b(stack_b, stack_a->head->value);
        handle_ops(stack_b, ops, target_idx, rot);
        pb(stack_a, stack_b, ops, 1);
    }
}

static void push_to_a(t_stack *stack_a, t_stack *stack_b, t_ops *ops, t_rot *rot)
{
    int target_idx;

    rot->rotate = ra;
    rot->rev_rotate = rra;
    while (stack_b->size > 0)
    {
        target_idx = find_target_index_stack_a(stack_a, stack_b->head->value);
        handle_ops(stack_a, ops, target_idx, rot);
        pa(stack_b, stack_a, ops, 1);
    }
}

int insertion_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops, t_rot *rot)
{
    int min_idx;
    
    is_stack_a_size_3(stack_a, stack_b, ops);
    push_to_b(stack_a, stack_b, ops, rot);
    if (stack_a->size == 3)
        sort_three(stack_a, ops);
    push_to_a(stack_a, stack_b, ops, rot);
    min_idx = find_smallest_value_stack_a(stack_a);
    handle_ops(stack_a, ops, min_idx, rot);
    return (1);
}
