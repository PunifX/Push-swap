/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rev_rotate.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:59:02 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 10:59:02 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int rev_rotation(t_stack *src)
{
    if (!src || !src->head || src->size < 2)
        return (0);
    src->head = src->head->prev;
    return (1);
}
int rra(t_stack *stack_a, t_ops *ops, int nb_rev_rotation)
{
    int i = 0;
    int res = 0;
    while (i < nb_rev_rotation)
    {
        ft_printf("rra\n");
        res = rev_rotation(stack_a);
        ops->rra++;
        i++;
    }
    return (res);
}
int rrb(t_stack *stack_b, t_ops *ops, int nb_rev_rotation)
{
    int i = 0;
    int res = 0;
    while (i < nb_rev_rotation)
    {
        ft_printf("rrb\n");
        res = rev_rotation(stack_b);
        ops->rrb++;
        i++;
    }
    return (res);
}
int rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_rev_rotation)
{
    int i = 0;
    int res = 0;
    while (i < nb_rev_rotation)
    {
        if (rev_rotation(stack_a) && rev_rotation(stack_b))
        {
            ft_printf("rrr\n");
            ops->rrr++;
            res = 1;
        }
        i++;
    }
    return (res);
}