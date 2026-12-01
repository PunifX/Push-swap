/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:23:41 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/01 09:57:26 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

t_stack *merge(t_stack *stack_a, t_node *lefthead, t_node *righthead)
{
    
}

t_node *find_middle(t_stack *stack_a)
{
    int i;
    t_node *tmp;
    
    i = 0;
    tmp = stack_a->head;
    while (i < stack_a->size / 2)
    {
        tmp = tmp->next;
        i++;
    }
    return (tmp);
}

void *merge_sort(t_stack *stack_a, t_node *node)
{
    t_node *middle;
    t_node *lefthead;
    t_node *righthead;

    if (stack_a->size < 2 || !stack_a)
        return ;
    middle = find_middle(stack_a);
    lefthead = stack_a->head;
    righthead = middle->next;
    middle->next = lefthead
    lefthead->prev = middle;
    righthead->prev = stack_a->head->prev;
    stack_a->head->prev->next = righthead;
    lefthead = merge_sort(stack_a, lefthead);
    righthead = merge_sort(stack_a, righthead);
    return (merge(stack_a, lefthead, righthead));    
}