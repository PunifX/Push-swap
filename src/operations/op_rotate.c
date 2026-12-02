/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:00:10 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 11:00:10 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int rotate(t_stack *src)
{
    if (!src || !src->head || src->size < 2)
        return (0);
    src->head = src->head->next;
    return (1);
}
int ra(t_stack *stack_a, t_ops *ops, int nb_rotate)
{
    int i = 0;
    int res = 0;
    while (i < nb_rotate)
    {
        ft_printf("ra\n");
        res = rotate(stack_a);
        ops->ra++;
        i++;
    }
    return (res);
}

int rb(t_stack *stack_b, t_ops *ops, int nb_rotate)
{
    int i = 0;
    int res = 0;
    while (i < nb_rotate)
    {
        ft_printf("rb\n");
        res = rotate(stack_b);
        ops->rb++;
        i++;
    }
    return (res);
}


int rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_rotate)
{
    int i = 0;
    int res = 0;
    while (i < nb_rotate)
    {
        if (rotate(stack_a) && rotate(stack_b))
        {
            ft_printf("rr\n");
            ops->rr++;
            res = 1;
        }
        i++;
    }
    return (res);
}
