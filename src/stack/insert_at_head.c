/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insert_at_head.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:11:11 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/29 09:30:14 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void insert_at_head(t_stack *stack_a, t_node *node)
{
    t_node *a_top;

    a_top = stack_a->head;
    if (!stack_a || !node)
        return ;
    if (stack_a->size < 1)
    {
        stack_a->head = node;
        node->next = node;
        node->prev = node;
        stack_a->size++;
        return ;
    }
    node->next = a_top;
    a_top->prev = node;
    node->prev = stack_a->head->prev;
    stack_a->head->prev->next = node;
    stack_a->head = node;
    stack_a->size++;
}