/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_target_index_stack_a.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:22:23 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/07 10:37:29 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int find_min_index(t_stack *stack)
{
    int     i;
    int     min_idx;
    long    min_val;
    t_node  *curr;

    i = 0;
    min_idx = 0;
    min_val = LONG_MAX;
    curr = stack->head;
    while (i < stack->size)
    {
        if (curr->value < min_val)
        {
            min_val = curr->value;
            min_idx = i;
        }
        curr = curr->next;
        i++;
    }
    return (min_idx);
}

int find_target_index_stack_a(t_stack *stack_a, int val)
{
    int     i;
    int     target_idx;
    long    best;
    t_node  *curr;

    i = 0;
    target_idx = -1;
    best = LONG_MAX;
    curr = stack_a->head;
    while (i < stack_a->size)
    {
        if (curr->value > val && curr->value < best)
        {
            best = curr->value;
            target_idx = i;
        }
        curr = curr->next;
        i++;
    }
    if (target_idx == -1)
        return (find_min_index(stack_a));
    return (target_idx);
}
