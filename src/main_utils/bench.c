/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:02:53 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 16:02:53 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int total_ops(t_ops *ops)
{
    return (ops->pa + ops->pb + ops->ra + ops->rb + ops->rr +
                    ops->rra + ops->rrb + ops->rrr + ops->sa + ops->sb);
}

static char *sort_name(t_param *flag)
{
    if (flag->adaptive)
        return ("adaptive");
    if (flag->simple)
        return ("simple");
    if (flag->medium)
        return ("medium");
    return ("complex");
}

static char *complexity(t_param *flag)
{
    if (flag->simple)
        return ("O(n²)");
    if (flag->medium)
        return ("O(n√n)");
    return ("O(nlog(n))");
}

static void print_ops(t_ops *ops)
{
    ft_printf("[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",ops->sa,ops->sb,ops->ss,ops->pa,ops->pb);
    ft_printf("[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",ops->ra,ops->rb,ops->rr,ops->rra,ops->rrb,ops->rrb,ops->rrr); 
}

void print_bench(t_data *data, float disorder)
{
    int pct;

    pct = (int)(disorder *10000 + 0.5);
    ft_printf("[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10);
    ft_printf("[bench]: strategy: %s / %s\n", sort_name(&data->param), complexity(&data->param));
    ft_printf("[bench]: total_ops: %d\n", total_ops(&data->ops));
    print_ops(&data->ops);
}