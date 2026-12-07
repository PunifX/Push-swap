/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_target_index_stack_b.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:16:08 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/07 11:34:22 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int find_largest_index(t_stack *stack_b)
{
    int i;
    long b_max_val;
    int b_max_idx;
    t_node *curr;

    i = 0;
    b_max_val = LONG_MIN;
    b_max_idx = 0;
    curr = stack_b->head;
    while (i < stack_b->size)
    {
        if (curr->value > b_max_val)
        {
            b_max_val = curr->value;
            b_max_idx = i;
        }
        curr = curr->next;
        i++;
    }
    return (b_max_idx);
}

int find_target_index_stack_b(t_stack *stack_b, int val)
{
    int i;
    int target_idx;
    long best_smaller;
    t_node *curr;

    i = 0;
    target_idx = -1;
    best_smaller = LONG_MIN;
    curr = stack_b->head;
    while (i < stack_b->size)
    {
        if (curr->value < val && curr->value > best_smaller)
        {
            best_smaller = curr->value;
            target_idx = i;
        }
        curr = curr->next;
        i++;
    }
    if (target_idx == -1)
        return (find_largest_index(stack_b));
    return (target_idx);
}
