/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_target_index.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:16:08 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 14:16:51 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/push_swap.h"

int find_target_index(t_stack *stack_b, int val)
{
    int i = 0;
    int target_idx = -1;
    int best_smaller = INT_MIN;
    int b_max_idx = 0;
    int b_max_val = INT_MIN;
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

int find_target_index_stack_a(t_stack *stack_a, int val)
{
    int i = 0;
    int target_idx = -1;
    int best_largest = INT_MAX;
    int a_min_idx = 0;
    int a_min_val = INT_MAX;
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