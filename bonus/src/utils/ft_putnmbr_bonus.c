/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnmbr_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 08:31:35 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/28 18:57:02 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

static int	ft_put_nmbr(int number)
{
	int	count;
	int	size;

	size = 0;
	count = 0;
	if (number > 9)
	{
		count = ft_put_nmbr(number / 10);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar((number % 10) + '0');
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_put_decimal_int(int number)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number == -2147483648)
	{
		size = ft_putstr("-2147483648");
		return (size);
	}
	else if (number < 0)
	{
		size = ft_putchar('-');
		if (size == -1)
			return (-1);
		number *= -1;
	}
	count = ft_put_nmbr(number);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_put_unsigned_decimal(unsigned int number)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number > 9)
	{
		count = ft_put_unsigned_decimal(number / 10);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar((number % 10) + '0');
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

int	ft_putnmbr(long number, char Char)
{
	int	size;

	size = 0;
	if (Char == 'd' || Char == 'i')
		return (ft_put_decimal_int((int)number));
	if (Char == 'u')
		return (ft_put_unsigned_decimal((unsigned int)number));
	return (size);
}
