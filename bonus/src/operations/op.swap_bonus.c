/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op.swap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:02 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:03 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

static int	swap(t_stack *src)
{
	t_node	*first;
	t_node	*second;

	if (src->size <= 1)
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

void	sa(t_stack *stack_a)
{
	swap(stack_a);
}

void	sb(t_stack *stack_b)
{
	swap(stack_b);
}

void	ss(t_stack *stack_a, t_stack *stack_b)
{
	if (swap(stack_a) && swap(stack_b))
		return ;
}
