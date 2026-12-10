/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder_zero.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:16:52 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:16:53 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	clean(t_data *data)
{
	stack_clear(&data->stack_a);
	stack_clear(&data->stack_b);
	return (1);
}

static int	total_ops(t_ops *ops)
{
	return (ops->pa + ops->pb + ops->ra + ops->rb + ops->rr + ops->rra
		+ ops->rrb + ops->rrr + ops->sa + ops->sb + ops->ss);
}

static void	print_bench_zero(t_data *data, float disorder)
{
	int	pct;

	pct = (int)(disorder * 10000 + 0.5);
	ft_dprintf(2, "[bench]: disorder: %d.%d%d%%\n", pct / 100, (pct / 10) % 10,
		pct % 10);
	ft_dprintf(2, "[bench]: strategy: simple / O(n²)\n");
	ft_dprintf(2, "[bench]: total_ops: %d\n", total_ops(&data->ops));
	ft_dprintf(2, "[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",
		data->ops.sa, data->ops.sb, data->ops.ss, data->ops.pa, data->ops.pb);
	ft_dprintf(2, "[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",
		data->ops.ra, data->ops.rb, data->ops.rr, data->ops.rra, data->ops.rrb,
		data->ops.rrr);
}

int	disorder_zero(float disorder, t_data *data)
{
	if (disorder != 0)
		return (0);
	if (data->param.bench)
	{
		print_bench_zero(data, disorder);
		return (clean(data));
	}
	else
		return (clean(data));
}
