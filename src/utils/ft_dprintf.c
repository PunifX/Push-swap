/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:17 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:18 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	ft_checktype(const char *format, size_t index, va_list *args,
		int fd)
{
	int	count;

	count = 0;
	if (format[index] == 'c')
		count = ft_putchar(va_arg(*args, int), fd);
	if (format[index] == 'd' || format[index] == 'u' || format[index] == 'i')
		count = ft_putnmbr(va_arg(*args, long), format[index], fd);
	if (format[index] == 's')
		count = ft_putstr(va_arg(*args, char *), fd);
	if (format[index] == '%')
		count = ft_putchar('%', fd);
	return (count);
}

static int	ft_check(const char *format, size_t index)
{
	size_t	next_index;

	next_index = index + 1;
	if (format[index] == '%' && (format[next_index] == 'c'
			|| format[next_index] == 'd' || format[next_index] == 'u'
			|| format[next_index] == 'i' || format[next_index] == 's'
			|| format[next_index] == '%'))
		return (1);
	return (0);
}

static int	ft_sizewriter(const char *format, va_list *args, size_t index,
		int fd)
{
	int	size;
	int	check;

	size = 0;
	while (format[index])
	{
		check = 0;
		if (ft_check(format, index))
		{
			check = ft_checktype(format, ++index, args, fd);
			if (check == -1)
				return (-1);
			size += check;
		}
		else
		{
			check = ft_putchar(format[index], fd);
			if (check == -1)
				return (-1);
			size += check;
		}
		index++;
	}
	return (size);
}

int	ft_dprintf(int fd, const char *format, ...)
{
	int		size;
	va_list	args;
	size_t	index;

	if (!format)
		return (-1);
	va_start(args, format);
	size = 0;
	index = 0;
	size = ft_sizewriter(format, &args, index, fd);
	va_end(args);
	return (size);
}
