/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:26:21 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/05 09:13:18 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

static int	calculate_number(const char *s, int i, int count_minus,
		t_error *error)
{
	long	res;

	res = 0;
	while (s[i] >= '0' && s[i] <= '9')
	{
		res = (res * 10) + (s[i] - '0');
		if (res > (long)INT_MAX + count_minus)
			return (error_handler(error));
		i++;
	}
	if (count_minus)
		return (res * (-1));
	return (res);
}

int	ft_atoi(char *s, t_error *error)
{
	int	i;
	int	sign;
	int	res;

	i = 0;
	sign = 0;
	res = 0;
	if (is_valid_para(s))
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
