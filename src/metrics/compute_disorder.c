/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compute_disorder.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:19:20 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 11:19:20 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static float calculating_disorder(t_stack *stack, t_node *curr, t_node *next)
{
	int i;
	int j;
	int mistakes;
	int total_pairs;

	i = 0;
	mistakes = 0;
	total_pairs = 0;
	while (i < stack->size - 1)
	{
		j = i + 1;
		while (j < stack->size)
		{
			total_pairs += 1;
			if (curr->value > next->value)
				mistakes += 1;
			next = next->next;
			j++;
		}
		curr = curr->next;
		next = curr->next;
		i++;
	}
	return ((float) mistakes / (float) total_pairs);
}

float	compute_disorder(t_stack *stack)
{
	t_node *curr;;
	t_node *next;

	curr = stack->head;
	next = curr->next;
	if (!stack->head || stack->size < 2)
		return (0);
	return (calculating_disorder(stack, curr, next));
}
