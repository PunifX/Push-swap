/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:50 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:50 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	radix_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	int	max;
	int	bit;
	int	index;
	int	rank;

	rank_assign(stack_a);
	max = stack_a->size - 1;
	bit = 0;
	while (max >> bit)
	{
		index = stack_a->size;
		while (index)
		{
			rank = stack_a->head->rank;
			if (rank >> bit & 1)
				ra(stack_a, ops, 1);
			else
				pb(stack_a, stack_b, ops, 1);
			index--;
		}
		while (stack_b->head)
			pa(stack_b, stack_a, ops, 1);
		bit++;
	}
}
