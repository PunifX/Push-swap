/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_target_index_stack_b.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:16:08 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:35:59 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

int find_target_index_stack_b(t_stack *stack_b, int val)
{
    int i = 0;
    int target_idx = -1;
    long best_smaller = LONG_MIN;
    int b_max_idx = 0;
    long b_max_val = LONG_MIN;
    t_node *curr = stack_b->head;
    while (i < stack_b->size)
    {
        if (curr->value > b_max_val)
        {
            b_max_val = curr->value;
            b_max_idx = i;
        }
        if (curr->value < val && curr->value > best_smaller)
        {
            best_smaller = curr->value;
            target_idx = i;
        }
        curr = curr->next;
        i++;
    }
    if (target_idx == -1)
        return (b_max_idx);
    return (target_idx);
}
