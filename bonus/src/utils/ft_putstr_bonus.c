/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 09:03:50 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/28 18:57:22 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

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
