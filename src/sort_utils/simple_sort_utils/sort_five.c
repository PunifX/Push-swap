/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_five.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 15:57:44 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/10 16:41:22 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/push_swap.h"

void	sort_five(t_data *data)
{
	int	size;
	int	i;

	if (!data->disorder)
		return ;
	i = 0;
	rank_assign(&data->stack_a);
	size = data->stack_a.size;
	while (i < size - 3)
	{
		if (data->stack_a.head->rank < size - 3)
		{
			pb(&data->stack_a, &data->stack_b, &data->ops, 1);
			i++;
		}
		ra(&data->stack_a, &data->ops, 1);
	}
	sort_three(data);
	if (data->stack_b.head->value < data->stack_b.head->next->value)
		rb(&data->stack_b, &data->ops, 1);
	while (data->stack_b.size)
		pa(&data->stack_b, &data->stack_a, &data->ops, 1);
}
