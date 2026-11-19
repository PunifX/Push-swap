/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 09:03:50 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/05 08:49:40 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *String)
{
	int		count;
	int		size;
	size_t	index;

	count = 0;
	index = 0;
	size = 0;
	if (!String)
	{
		count = ft_putstr("(null)");
		return (count);
	}
	while (String[index])
	{
		count = ft_putchar(String[index]);
		if (count == -1)
			return (-1);
		size += count;
		index++;
	}
	return (size);
}
