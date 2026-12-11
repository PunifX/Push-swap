/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:25:00 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/11 09:53:21 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	is_stack_a_size_3(t_data *data)
{
	if (data->stack_a.size <= 3)
	{
		sort_three(data);
		return ;
	}
	pb(&data->stack_a, &data->stack_b, &data->ops, 2);
}

static void	push_to_b(t_data *data)
{
	int	target_idx;

	while (data->stack_a.size > 3)
	{
		target_idx = find_target_index_stack_b(&data->stack_b,
				data->stack_a.head->value);
		handle_ops_b(&data->stack_b, &data->ops, target_idx);
		pb(&data->stack_a, &data->stack_b, &data->ops, 1);
	}
}

static void	push_to_a(t_data *data)
{
	int	target_idx;

	while (data->stack_b.size > 0)
	{
		target_idx = find_target_index_stack_a(&data->stack_a,
				data->stack_b.head->value);
		handle_ops_a(&data->stack_a, &data->ops, target_idx);
		pa(&data->stack_b, &data->stack_a, &data->ops, 1);
	}
}

int	insertion_sort(t_data *data)
{
	int	min_idx;

	if (!data->disorder)
		return (1);
	is_stack_a_size_3(data);
	push_to_b(data);
	if (data->stack_a.size == 3)
		sort_three(data);
	push_to_a(data);
	min_idx = find_smallest_value_stack_a(&data->stack_a);
	handle_ops_a(&data->stack_a, &data->ops, min_idx);
	return (1);
}
