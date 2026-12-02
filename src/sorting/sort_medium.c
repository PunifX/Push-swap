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

void merge_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
    sort_a(stack_a, stack_b, ops, stack_a->size);
}