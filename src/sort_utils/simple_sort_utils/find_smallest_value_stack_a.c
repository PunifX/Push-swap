/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_smallest_value_stack_a.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:17:29 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/04 15:35:37 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

int find_smallest_value_stack_a(t_stack *stack_a)
{
    long smallest = LONG_MAX;
    int min_idx = 0;
    int i = 0;
    t_node *curr = stack_a->head;
    while (i < stack_a->size)
    {
        if (curr->value < smallest)
        {
            smallest = curr->value;
            min_idx = i;
        }
        curr = curr->next;
        i++;
    }
    return (min_idx);
}