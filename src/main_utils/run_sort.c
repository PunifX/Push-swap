/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:46:45 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/08 17:23:18 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	run_sort(t_data *data)
{
	if (data->param.simple)
		insertion_sort(&data->stack_a, &data->stack_b, &data->ops);
	else if (data->param.medium)
		chunk_based_sort(data);
	else if (data->param.complex)
		radix_sort(&data->stack_a, &data->stack_b, &data->ops);
}

void	run_sort_adaptive(t_data *data, float disorder)
{
	if (data->stack_a.size == 5 || data->stack_a.size == 4)
	{
		sort_five(&data->stack_a, &data->stack_b, &data->ops);
		return ;
	}
	if (data->stack_a.size <= 3)
	{
		sort_three(&data->stack_a, &data->ops);
		return ;
	}
	if (disorder < 0.2)
		data->param.simple = 1;
	else if (disorder < 0.5)
		data->param.medium = 1;
	else
		data->param.complex = 1;
	return (run_sort(data));
}
