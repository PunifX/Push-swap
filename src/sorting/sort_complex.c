/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:50 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/11 10:00:28 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	core_sort(t_data *data, int bit)
{
	int	index;
	int	rank;
	
	index = data->stack_a.size;
	while (index)
	{
		rank = data->stack_a.head->rank;
		if (rank >> bit & 1)
			ra(&data->stack_a, &data->ops, 1);
		else
			pb(&data->stack_a, &data->stack_b, &data->ops, 1);
		index--;
	}
	while (data->stack_b.head)
		pa(&data->stack_b, &data->stack_a, &data->ops, 1);
}

void	radix_sort(t_data *data)
{
	int	max;
	int	bit;

	if (!data->disorder)
		return ;
	rank_assign(&data->stack_a);
	max = data->stack_a.size - 1;
	bit = 0;
	while (max >> bit)
	{
		core_sort(data, bit);
		bit++;
	}
}
