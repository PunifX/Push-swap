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

#include "../../include/bonus.h"

static	float	loop_compute(t_stack *stack, int total_pairs, t_node *curr
	, int mistakes)
{
	int		i;
	int		j;
	t_node	*next;

	i = 0;
	next = curr->next;
	while (i < stack->size - 1)
	{
		j = i + 1;
		while (j < stack->size)
		{
			total_pairs++;
			if (curr->value > next->value)
				mistakes++;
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
	int		mistakes;
	int		total_pairs;
	t_node	*curr;

	curr = stack->head;
	total_pairs = 0;
	mistakes = 0;
	if (!stack->head || stack->size < 2)
		return (0);
	return ((float) loop_compute(stack, total_pairs, curr, mistakes));
}
