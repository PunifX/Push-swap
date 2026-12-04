/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_a.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:45:26 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:34:43 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void merge_a(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int a_len, int b_len)
{
     int total;
     int fwd;

     total = a_len + b_len;
     while (b_len > 0)
     {
        if (a_len > 0 && stack_a->head->value <= stack_b->head->value)
        {
            ra(stack_a, ops, 1);
            a_len--;
        }
        else
        {
            pa(stack_b, stack_a, ops, 1);
            ra(stack_a, ops, 1);
            b_len--;
        }
     }
     fwd = a_len + stack_a->size - total;
     if (fwd < total - a_len)
        ra(stack_a, ops, fwd);
    else
        rra(stack_a, ops, total - a_len);     
}