/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:43 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:44 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	merge_to_dst(t_stack *dst, t_node *a_top)
{
	t_node	*last_node;

	if (!dst->head || dst->size < 1)
	{
		dst->head = a_top;
		a_top->next = a_top;
		a_top->prev = a_top;
	}
	else
	{
		last_node = dst->head->prev;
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

	if (!src || !dst || src->size < 1)
		return (0);
	a_top = src->head;
	if (src->size == 1)
		src->head = NULL;
	else
	{
		src->head->prev->next = src->head->next;
		src->head->next->prev = src->head->prev;
		src->head = src->head->next;
	}
	src->size--;
	merge_to_dst(dst, a_top);
	return (1);
}

int	pa(t_stack *stack_b, t_stack *stack_a, t_ops *ops, int nb_pushs)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	while (i < nb_pushs)
	{
		ft_dprintf(1, "pa\n");
		res = push(stack_b, stack_a);
		ops->pa++;
		i++;
	}
	return (res);
}

int	pb(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_pushs)
{
	int	i;
	int	res;

	res = 0;
	i = 0;
	while (i < nb_pushs)
	{
		ft_dprintf(1, "pb\n");
		res = push(stack_a, stack_b);
		ops->pb++;
		i++;
	}
	return (res);
}
