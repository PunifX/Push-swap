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

#include "../include/bonus.h"

static int rev_rotation(t_stack *src)
{
    if (!src || !src->head || src->size < 2)
        return 0;
    src->head = src->head->prev;
    return 1;
}
void rra(t_stack *stack_a)
{
        rev_rotation(stack_a);
}

void rrb(t_stack *stack_b)
{
        rev_rotation(stack_b);
}
void rrr(t_stack *stack_a, t_stack *stack_b)
{
    if (rev_rotation(stack_a) && rev_rotation(stack_b))
        return ;
}