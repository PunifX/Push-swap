/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:46:45 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/10 16:48:57 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	run_sort(t_data *data)
{
		if (data->stack_a.size <= 3)
	{
		sort_three(data);
		return ;
	}
	if (data->param.simple)
		insertion_sort(data);
	else if (data->param.medium)
		chunk_based_sort(data);
	else if (data->param.complex)
		radix_sort(data);
}

void	run_sort_adaptive(t_data *data)
{
	if (data->disorder < 0.2)
		data->param.simple = 1;
	else if (data->disorder >= 0.2 && data->disorder < 0.5)
		data->param.medium = 1;
	else
		data->param.complex = 1;
	if (data->stack_a.size <= 3)
	{
		sort_three(data);
		return ;
	}
	if (data->stack_a.size <= 5)
	{
		sort_five(data);
		return ;
	}
	return (run_sort(data));
}
