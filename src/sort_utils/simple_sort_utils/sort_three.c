/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:18:28 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/10 16:27:09 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

static int	max_value(int a, int b, int c)
{
	int	max;

	max = a;
	if (b > max)
		max = b;
	if (c > max)
		max = c;
	return (max);
}

void	sort_three(t_data *data)
{
	int	a;
	int	b;
	int	c;
	int	max;

	
	if (data->disorder == 0)
		return;
	a = data->stack_a.head->value;
	b = data->stack_a.head->next->value;
	c = data->stack_a.head->prev->value;
	max = max_value(a, b, c);
	if (a < b && b < c)
		return ;
	if (max == a)
		ra(&data->stack_a, &data->ops, 1);
	if (max == b)
		rra(&data->stack_a, &data->ops, 1);
	if (data->stack_a.head->value > data->stack_a.head->next->value)
		sa(&data->stack_a, &data->ops, 1);
	return ;
}
