/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insert_at_tail.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:29:28 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/05 01:07:42 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void insert_at_tail(t_stack *stack_a, t_node *node)
{
    t_node *last_node;

    if (!node || !stack_a)
        return ;
    if (stack_a->size == 0)
    {
        node->next = node;
        node->prev = node;
        stack_a->head = node;
        stack_a->size = 1;
        return ;
    }
    last_node = stack_a->head->prev;
    node->prev = last_node;
    last_node->next = node;
    node->next = stack_a->head;
    stack_a->head->prev = node;
    stack_a->size++;
}
