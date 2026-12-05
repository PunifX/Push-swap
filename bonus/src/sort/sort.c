/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:10 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:10 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/bonus.h"

int	ft_sort(t_stack *stack_a, t_stack *stack_b, char *line)
{
	if (!(ft_strcmp(line, "pb\n")))
		pb(stack_a, stack_b);
	else if (!(ft_strcmp(line, "pa\n")))
		pa(stack_b, stack_a);
	else if (!(ft_strcmp(line, "rra\n")))
		rra(stack_a);
	else if (!(ft_strcmp(line, "rrb\n")))
		rrb(stack_b);
	else if (!(ft_strcmp(line, "rrr\n")))
		rrr(stack_a, stack_b);
	else if (!(ft_strcmp(line, "ra\n")))
		ra(stack_a);
	else if (!(ft_strcmp(line, "rb\n")))
		rb(stack_b);
	else if (!(ft_strcmp(line, "rr\n")))
		rr(stack_a, stack_b);
	else if (!(ft_strcmp(line, "sa\n")))
		sa(stack_a);
	else if (!(ft_strcmp(line, "sb\n")))
		sb(stack_b);
	else if (!(ft_strcmp(line, "ss\n")))
		ss(stack_a, stack_b);
	else
		return (0);
	return (1);
}
