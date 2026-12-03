/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:26:21 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 22:03:48 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int  calculate_number(const char *s, int i, int count_minus, t_error *error)
{
	long	res;

	res = 0;
	while (s[i] >= '0' && s[i] <= '9')
	{
		res = (res * 10) + (s[i] - '0');
		i++;
	}
	if (count_minus)
		res = res * (-1);
	if (res > INT_MAX || res < INT_MIN)
		return (error_handler(error));
	return (res);
}

int ft_atoi(char *s, t_error *error)
{
	int i;
	int sign;
	int res;

	i = 0;
	sign = 0;
	res = 0;
	if (is_numbers_valid(s))
		return (error_handler(error));
	while (s[i] == ' ' || (s[i] >= 9 && s[i] <= 13))
		i++;
	if (s[i] == '+' || s[i] == '-')
	{
		if (s[i] == '-')
			sign = 1;
		i++;
	}
	res = calculate_number(s, i, sign, error);
	return (res);
}
