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

static int find_small(t_stack *stack_b, int value)
{
	int	index;
	int	best_index;
	int	best_value;
	t_stack *curr;

	best_index = -1;
	index = 0;
	curr = stack_b->head;
	best_value = 0;

	while(index < stack_b->size)
	{
		if (value > curr->value && (value > best_value || best_index == -1))
		{
			best_index = index;
			best_value = curr->value;
		}
		curr = curr->next;
		index++;
	}
}
static int	find_biggest(t_stack *stack_a, int value)
{

}
static void	push_b(t_stack *stack_a, t_stack *stack_b,t_ops *ops)
{
	int	index;

	pb(stack_a,stack_b,ops,2);
	while(stack_a->size > 3)
	{
		index = find_small(stack_b, stack_a->value);
		if (index >= stack_b->size / 2)
			rrb(stack_b,ops,stack->size - index);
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
		index = find_biggest(stack_a, stack_b->value);
		if (index >= stack_a->size / 2)
			rra(stack_b,ops,stack->size - index);
		else
			ra(stack_b,ops,1,index);
		pa(stack_b,stack_a,ops,1);
	}
}

int	insertion_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	if (stack_a->size == 3)
	{
		sort_three(stack_a,ops);
		return ;
	} 
	push_b(stack_a,stack_b,ops);
	push_a(stack_a,stack_b,ops);
	return (resort(stack_a,ops));
}