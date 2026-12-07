/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:08:51 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:12:53 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

static void	core_push(t_stack *src, t_stack *dst, t_node *last_node,
		t_node *a_top)
{
	if (src->size == 1)
		src->head = NULL;
	else
	{
		src->head->prev->next = src->head->next;
		src->head->next->prev = src->head->prev;
		src->head = src->head->next;
	}
	src->size--;
	if (!dst->head || dst->size < 1)
	{
		dst->head = a_top;
		a_top->next = a_top;
		a_top->prev = a_top;
	}
	else
	{
		last_node->next = a_top;
		a_top->prev = last_node;
		a_top->next = dst->head;
		dst->head->prev = a_top;
		dst->head = a_top;
	}
	dst->size++;
}

static int	push(t_stack *src, t_stack *dst)
{
	t_node	*a_top;
	t_node	*last_node;

	if (!src || !dst || src->size < 1)
		return (0);
	last_node = NULL;
	if (dst->head)
		last_node = dst->head->prev;
	a_top = src->head;
	core_push(src, dst, last_node, a_top);
	return (1);
}

void	pa(t_stack *stack_b, t_stack *stack_a)
{
	push(stack_b, stack_a);
}

void	pb(t_stack *stack_a, t_stack *stack_b)
{
	push(stack_a, stack_b);
}
