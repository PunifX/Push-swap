/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op.swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:39 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/11 17:22:53 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	swap(t_stack *src)
{
	t_node	*first;
	t_node	*second;

	if (!src->head || src->size <= 1)
		return (0);
	first = src->head;
	second = src->head->next;
	first->next = second->next;
	second->next->prev = first;
	second->next = first;
	second->prev = first->prev;
	first->prev->next = second;
	first->prev = second;
	src->head = second;
	return (1);
}

int	sa(t_stack *stack_a, t_ops *ops, int nb_swaps)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	while (i < nb_swaps)
	{
		ft_dprintf(1, "sa\n");
		res = swap(stack_a);
		ops->sa++;
		i++;
	}
	return (res);
}

int	sb(t_stack *stack_b, t_ops *ops, int nb_swaps)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	while (i < nb_swaps)
	{
		ft_dprintf(1, "sb\n");
		res = swap(stack_b);
		ops->sb++;
		i++;
	}
	return (res);
}

int	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_swaps)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	while (i < nb_swaps)
	{
		if (swap(stack_a) && swap(stack_b))
		{
			ft_dprintf(1, "ss\n");
			ops->ss++;
			res = 1;
		}
		i++;
	}
	return (res);
}
