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

#include "./include/push_swap.h"

static int rotate(t_stack *src)
{
    if (!src || !src->head || src->size < 2)
        return (0);
    src->head = src->head->next;
    return (1);
}
int ra(t_stack *stack_a, int nb_rotate)
{
    int i = 0;
    int res = 0;
    while (i < nb_rotate)
    {
        printf("ra\n");
        res = rotate(stack_a);
        i++;
    }
    return (res);
}

int rb(t_stack *stack_b, int nb_rotate)
{
    int i = 0;
    int res = 0;
    while (i < nb_rotate)
    {
        printf("rb\n");
        res = rotate(stack_b);
        i++;
    }
    return (res);
}

int rr(t_stack *stack_a, t_stack *stack_b, int nb_rotate)
{

    if (ra(stack_a, nb_rotate) && rb(stack_b, nb_rotate))
    {
        printf("rr\n");
        return (1);
    }
    return (0);
}