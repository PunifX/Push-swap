/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder_zero.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:16:52 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 15:53:32 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	clean(t_data *data)
{
	stack_clear(&data->stack_a);
	stack_clear(&data->stack_b);
	return (1);
}
int	disorder_zero(float disorder, t_data *data)
{
	if (disorder != 0)
		return (0);
	if (data->param.bench)
	{
		print_bench(data, disorder);
		return (clean(data));
	}
	else
		return (clean(data));
}
