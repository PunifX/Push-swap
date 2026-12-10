/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:26:49 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/10 16:50:10 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static void	init_data(t_data *data)
{
	stack_setup(&data->stack_a);
	stack_setup(&data->stack_b);
	ops_setup(&data->ops);
	init_flags(&data->param);
	init_error(&data->error);
}

static void	clean(t_data *data)
{
	stack_clear(&data->stack_a);
	stack_clear(&data->stack_b);
}

static int	fail(t_data *data)
{
	clean(data);
	ft_dprintf(2, "Error\n");
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc <= 1)
		return (0);
	init_data(&data);
	if (parse_input(&data, argc, argv) == -1)
		return (fail(&data));
	if (!data.stack_a.head)
	{
		clean(&data);
		return (0);
	}
	data.disorder = compute_disorder(&data.stack_a);
	if (data.param.adaptive)
		run_sort_adaptive(&data);
	else
		run_sort(&data);
	if (data.param.bench)
		print_bench(&data);
	clean(&data);
	return (0);
}
