/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                               +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:23:41 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/01 11:35:09 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"
#include <stdio.h>

t_node *merge(t_stack *stack_a, int left_len, int right_len, t_node *lefthead, t_node *righthead)
{
    t_node *tmp;
    t_node *tail;
    t_node *first;
    tmp = create_node(-1);
    if (!tmp)
    {
        ft_printf("tmp allocation failed\n");
        return (NULL);
    }
    first = NULL;
    tail = tmp;
    while (left_len > 0 && right_len > 0)
    {
        if (lefthead->value <= righthead->value)
        {
            tail->next = lefthead;
            lefthead->prev = tail;
            tail = lefthead;
            lefthead = lefthead->next;
            left_len--;
        }
        else{
            tail->next = righthead;
            righthead->prev = tail;
            tail = righthead;
            righthead = righthead->next;
            right_len--;
        }
    }
    ft_printf("left_len: %d || right_len : %d || lefthead_value : %d || righthead  %d\n" , left_len, right_len,
        lefthead->value , righthead->value);
    while (left_len > 0)
    {
        tail->next = lefthead;
        lefthead->prev = tail;
        tail = lefthead;
        lefthead = lefthead->next;
        left_len--;
    }
    while (right_len > 0)
    {
        tail->next = righthead;
        righthead->prev = tail;
        tail = righthead;
        righthead = righthead->next;
        right_len--;
    }
    first = tmp->next;
    ft_printf("tmp %d || tmp next : %d\n" , tmp->value, tmp->next->value);
    tail->next = first;
    first->prev = tail;
    free(tmp);
    stack_a->head = first;
    return (stack_a->head);
}

t_node *find_middle(t_node *lst, int size)
{
    int i;
    t_node *tmp;
    
    i = 0;
    tmp = lst;
    while (i < size / 2)
    {
        tmp = tmp->next;
        i++;
    }
    return (tmp);
}

t_node *merge_sort(t_stack *stack_a, int size,  t_node *node)
{
    int left_len;
    int right_len;
    t_node *middle;
    t_node *lefthead;
    t_node *righthead;
    t_node *tail;

    if (!stack_a || size < 2)
        return (node);
    tail = node->prev;
    left_len = (size / 2);
    right_len = size - left_len;
    lefthead = node;
    righthead = find_middle(node, size);
    lefthead = merge_sort(stack_a, left_len ,lefthead);
    righthead = merge_sort(stack_a, right_len, righthead);
    return (merge(stack_a, left_len , right_len, lefthead, righthead));
}
