/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_target_index_stack_a.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:22:23 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:35:49 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

int find_target_index_stack_a(t_stack *stack_a, int val)
{
    int i = 0;
    int target_idx = -1;
    long best_largest = LONG_MAX;
    int a_min_idx = 0;
    long a_min_val = LONG_MAX;
    t_node *curr = stack_a->head;
    while (i < stack_a->size)
    {
        if (curr->value < a_min_val)
        {
            a_min_val = curr->value;
            a_min_idx = i;
        }
        if (curr->value > val && curr->value < best_largest)
        {
            best_largest = curr->value;
            target_idx = i;
        }
        curr = curr->next;
        i++;
    }
    if (target_idx == -1)
        return (a_min_idx);
    return (target_idx);
}
