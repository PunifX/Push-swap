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

static int root_of_stack_size(int size)
{
    int root_n;

    root_n = 0;
    while (root_n * root_n < size)
        root_n++;
    return (root_n);
}

void  chunk_based(t_data *data)
{
    int root_n;
    int i;
    int size;

    if (data->stack_a.size == 3)
    {
        sort_three(&data->stack_a, &data->ops);
        return ;
    }

    i = 0;
    root_n = root_of_stack_size(data->stack_a.size);
    size = data->stack_a.size;
    rank_assign(&data->stack_a);
    while (i < size - 3)
    {
        if (data->stack_a.head->rank <= root_n + i && data->stack_a.head->rank < size - 3)
        {
            pb(&data->stack_a, &data->stack_b, &data->ops, 1);
            if (data->stack_b.head->rank < i)
                rb(&data->stack_b, &data->ops, 1);
            i++;
        }
        else
            ra(&data->stack_a, &data->ops, 1);
    }
    sort_three(&data->stack_a, &data->ops);
    i = 0;
    int pos;
    int target = size - 4; // 4
    t_node *curr;
    while (data->stack_b.size > 0)
    {
        pos = 0;
        curr = data->stack_b.head;
        while (curr->rank != target && pos < data->stack_b.size)
        {
            pos++;
            curr = curr->next;
        }
        if (pos <= data->stack_b.size / 2)
            rb(&data->stack_b, &data->ops, pos);
        else
            rrb(&data->stack_b, &data->ops, data->stack_b.size - pos);
        pa(&data->stack_b, &data->stack_a, &data->ops, 1);
        target--;
    }
}