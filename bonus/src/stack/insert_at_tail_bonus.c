/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insert_at_tail_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:29:28 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/05 09:09:19 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

void	insert_at_tail(t_stack *stack_a, t_node *node)
{
	t_node	*last_node;

	if (!node || !stack_a)
		return ;
	if (stack_a->size == 0)
	{
		node->next = node;
		node->prev = node;
		stack_a->head = node;
		stack_a->size = 1;
		return ;
	}
	last_node = stack_a->head->prev;
	node->prev = last_node;
	last_node->next = node;
	node->next = stack_a->head;
	stack_a->head->prev = node;
	stack_a->size++;
}
