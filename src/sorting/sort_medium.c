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

static root_of_stack_size(int size)
{
    int root_n;

    root_n = 0;
    while (root_n <= n / 2)
    {
        if (root_n * root_n == n)
            return (root_n);
        root_n++;
    }
    return (0);
}

int chunk_based(t_data *data)
{
    root_of_stack_size(data->stack_a.size);
}

int main (void)
{
    t_data data;
    int res = chunk_based(81);
    printf("size : %d || root of size : %d\n" , 100, res);
    return (0);
}