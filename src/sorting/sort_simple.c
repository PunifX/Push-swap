/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:25:00 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 22:16:45 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	ft_smallest_value(t_stack *stack_a)
{
	int	index;
	int	best_index;
	int	best_value;
	t_node *curr;
	best_value = stack_a->head->value;
	curr = stack_a->head;
	index = 0;
	best_index = 0;
	while(index < stack_a->size)
	{
		if (best_value > curr->value)
		{
			best_value = curr->value;
			best_index = index;
		}
		curr = curr->next;
		index++;
	}
	return best_index;
}
int	ft_biggest_value(t_stack *stack_b)
{
	int	index;
	int	best_index;
	int	best_value;
	t_node *curr;
	best_value = stack_b->head->value;
	curr = stack_b->head;
	index = 0;
	best_index = 0;
	while(index < stack_b->size)
	{
		if (best_value < curr->value)
		{
			best_value = curr->value;
			best_index = index;
		}
		curr = curr->next;
		index++;
	}
	return best_index;
}
static int find_small(t_stack *stack_b, int value)
{
	int	index;
	int	best_index;
	int	best_value;
	t_node *curr;

	best_index = -1;
	index = 0;
	curr = stack_b->head;
	best_value = 0;

	while(index < stack_b->size)
	{
		if (value > curr->value && (curr->value > best_value || best_index == -1))
		{
			best_index = index;
			best_value = curr->value;
		}
		curr = curr->next;
		index++;
	}
	if (best_index == -1)
		return (ft_biggest_value(stack_b));
	return best_index;
}
static int	find_biggest(t_stack *stack_a, int value)
{
	int	index;
	int	best_index;
	int	best_value;
	t_node *curr;

	best_index = -1;
	index = 0;
	curr = stack_a->head;
	best_value = 0;

	while(index < stack_a->size)
	{
		if (value < curr->value && (curr->value < best_value || best_index == -1))
		{
			best_index = index;
			best_value = curr->value;
		}
		curr = curr->next;
		index++;
	}
	if (best_index == -1)
		return (ft_smallest_value(stack_a));
	return best_index;
}
static void	push_b(t_stack *stack_a, t_stack *stack_b,t_ops *ops)
{
	int	index;

	pb(stack_a,stack_b,ops,2);
	while(stack_a->size > 3)
	{
		index = find_small(stack_b, stack_a->head->value);
		if (index >= stack_b->size / 2)
			rrb(stack_b,ops,stack_b->size - index);
		else
			rb(stack_b,ops,index);
		pb(stack_a,stack_b,ops,1);
	}
	sort_three(stack_a,ops);
}
static void push_a(t_stack *stack_a, t_stack *stack_b,t_ops *ops)
{
	int	index;

	while(stack_b->size)
	{
		index = find_biggest(stack_a, stack_b->head->value);
		if (index >= stack_a->size / 2)
			rra(stack_a,ops,stack_a->size - index);
		else
			ra(stack_a,ops,index);
		pa(stack_b,stack_a,ops,1);
	}
}
int	resort(t_stack *stack_a,t_ops *ops)
{
	int	index;

	index = ft_smallest_value(stack_a);
	if (index >= stack_a->size / 2)
		rra(stack_a,ops,stack_a->size -index);
	else
		ra(stack_a,ops, index);
	return 1;
}
int	insertion_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	if (stack_a->size == 3)
	{
		sort_three(stack_a,ops);
		return 1;
	} 
	push_b(stack_a,stack_b,ops);
	push_a(stack_a,stack_b,ops);
	return (resort(stack_a,ops));
}