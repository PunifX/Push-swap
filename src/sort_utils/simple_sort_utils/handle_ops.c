/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_ops.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:26:17 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 17:26:17 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void handle_ops_a(t_stack *stack, t_ops *ops, int target_idx)
{
    if (target_idx <= stack->size / 2)
        ra(stack, ops, target_idx);
    if (target_idx > stack->size / 2)
        rra(stack, ops, stack->size - target_idx);  
}

void handle_ops_b(t_stack *stack, t_ops *ops, int target_idx)
{
    if (target_idx <= stack->size / 2)
        rb(stack, ops, target_idx);
    if (target_idx > stack->size / 2)
        rrb(stack, ops, stack->size - target_idx);  
}