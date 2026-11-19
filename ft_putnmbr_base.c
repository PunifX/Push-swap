/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnmbr_base.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 10:18:01 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/19 09:48:21 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_puthex_memory(unsigned long number)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number >= 16)
	{
		count = ft_puthex_memory(number / 16);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar("0123456789abcdef"[(number % 16)]);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_puthex(unsigned int number)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number >= 16)
	{
		count = ft_puthex(number / 16);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar("0123456789abcdef"[(number % 16)]);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_puthex_big(unsigned int number)
{
	int	count;
	int	size;

	count = 0;
	size = 0;
	if (number >= 16)
	{
		count = ft_puthex_big(number / 16);
		if (count == -1)
			return (-1);
		size += count;
	}
	count = ft_putchar("0123456789ABCDEF"[(number % 16)]);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

static int	ft_print_memory(unsigned long number)
{
	int	count;
	int	size;

	size = 0;
	count = ft_putstr("0x");
	if (count == -1)
		return (-1);
	size += 2;
	count = ft_puthex_memory(number);
	if (count == -1)
		return (-1);
	size += count;
	return (size);
}

int	ft_putnmbr_base(unsigned long number, char Char)
{
	int	size;

	size = 0;
	if (Char == 'p' && number == 0)
		return (ft_putstr("(nil)"));
	if (Char == 'p')
		return (ft_print_memory(number));
	else if (Char == 'x')
		return (ft_puthex(number));
	else if (Char == 'X')
		return (ft_puthex_big(number));
	return (size);
}
