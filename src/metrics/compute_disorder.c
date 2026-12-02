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

float	compute_disorder(t_stack *stack)
{
	int		mistakes = 0;
	int		total_pairs = 0;
	t_node	*curr = stack->head;
	t_node	*next = curr->next;
	int		i = 0;

	if (!stack->head || stack->size < 2)
		return (0);
	while (i < stack->size - 1)
	{
		int	j = i + 1;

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
		//we needed this so the next node pointer resets to the actuall valid positions
		i++;
	}
	return ((float) mistakes / (float) total_pairs);
}
