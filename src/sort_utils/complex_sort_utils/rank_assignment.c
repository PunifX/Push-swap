/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank_assignment.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:18:00 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:18:01 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void	rank_assign(t_stack *stack_a)
{
	t_node	*copy;
	int		i;
	int		j;
	int		rank;

	i = 0;
	while (i < stack_a->size)
	{
		j = 0;
		rank = 0;
		copy = stack_a->head;
		while (j < stack_a->size)
		{
			if (stack_a->head->value > copy->value)
				rank++;
			copy = copy->next;
			j++;
		}
		stack_a->head->rank = rank;
		stack_a->head = stack_a->head->next;
		i++;
	}
}
