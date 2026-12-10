/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnmbr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:12 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:12 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	ft_put_nmbr(int number, int fd)
{
	int	count;
	int	size;

	size = 0;
	count = 0;
	if (number > 9)
	{
		count = ft_put_nmbr(number / 10, fd);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar((number % 10) + '0', fd);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_put_decimal_int(int number, int fd)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number == -2147483648)
	{
		size = ft_putstr("-2147483648", fd);
		return (size);
	}
	else if (number < 0)
	{
		size = ft_putchar('-', fd);
		if (size == -1)
			return (-1);
		number *= -1;
	}
	count = ft_put_nmbr(number, fd);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_put_unsigned_decimal(unsigned int number, int fd)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number > 9)
	{
		count = ft_put_unsigned_decimal(number / 10, fd);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar((number % 10) + '0', fd);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

int	ft_putnmbr(long number, char Char, int fd)
{
	int	size;

	size = 0;
	if (Char == 'd' || Char == 'i')
		return (ft_put_decimal_int((int)number, fd));
	if (Char == 'u')
		return (ft_put_unsigned_decimal((unsigned int)number, fd));
	return (size);
}
