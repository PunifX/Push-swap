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

#include "push_swap.h"
#include <stdio.h>

void *merge(t_stack *stack_a, t_stack *stakc_b, int left_len, int right_len)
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

void *sort_a(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int size)
{
    int left_len;
    int right_len;
    int i;
    if (!stack_a || size < 2)
        return ;
    if (stack_a->size == 2)
        sa(stack_a, ops, 1);
    i = 0;
    left_len = (size / 2);
    right_len = size - left_len;
    while (i < left_len)
        pb(stack_a, stack_b, ops);
    
    sort_a(stack_a, stack_b ,right_len);
    sort_b(stack_a, stack_b ,left_len);
    merge(stack_a, stack_b, left_len , right_len);
}
void *sort_b(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int size)
{
    int a_len;
    int b_len;
    int i;
    if (!stack_a || size < 2)
        return ;
    if (stack_a->size == 2)
        sa(stack_a, ops, 1);
    i = 0;
    a_len = (size / 2);
    b_len = size - a_len;
    while (i < a_len)
        pa(stack_b, stack_a, ops);
    
    sort_a(stack_a, stack_b ,a_len);
    sort_b(stack_a, stack_b ,b_len);
    merge(stack_a, stack_b, left_len , right_len);
}
