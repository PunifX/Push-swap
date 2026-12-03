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

#include "../include/bonus.h"

static int rotate(t_stack *src)
{
    if (!src || !src->head || src->size < 2)
        return 0;
    src->head = src->head->next;
    return 1;
}
void ra(t_stack *stack_a)
{
        rotate(stack_a);
}

void rb(t_stack *stack_b)
{
        rotate(stack_b);
}


void rr(t_stack *stack_a, t_stack *stack_b)
{
       if (rotate(stack_a) && rotate(stack_b))
            return ;
}
