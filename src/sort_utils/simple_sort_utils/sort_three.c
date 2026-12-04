/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:18:28 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:34:40 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int max_value(int a, int b, int c)
{
    int max;

    max = a;
    if (b > max)
        max = b;
    if (c > max)
        max = c;
    return (max);
}

void sort_three(t_stack *stack_a, t_ops *ops)
{
    int a;
    int b;
    int c;
    int max;
    
    a = stack_a->head->value;
    b = stack_a->head->next->value;
    c = stack_a->head->prev->value;
    max = max_value(a, b, c);
    if (a < b  && b < c)
        return ;
    if (max == a) ra(stack_a, ops, 1);
    if (max == b) rra(stack_a, ops, 1);
    if (stack_a->head->value > stack_a->head->next->value) sa(stack_a, ops, 1);
    return ;
}
