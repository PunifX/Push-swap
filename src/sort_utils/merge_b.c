/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_b.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:49:53 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 00:30:40 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void merge_b(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int a_len, int b_len)
{
    int total;
    int fwd;
    total = a_len + b_len;
    while (a_len > 0)
    {
    if (b_len > 0 && stack_b->head->value <= stack_a->head->value)
    {
        rb(stack_b, ops, 1);
        b_len--;
    }
    else
    {
        pb(stack_a, stack_b, ops, 1);
        rb(stack_b, ops, 1);
        a_len--;
    }
    }
    fwd = a_len + stack_a->size - total;
    if (fwd < total - a_len)
        rb(stack_b, ops, fwd);
    else
        rrb(stack_b, ops, total - a_len);
}