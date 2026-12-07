/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:33 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:33 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

int	ft_strcmp(const char *string1, const char *string2)
{
	size_t	i;

	i = 0;
	while (string1[i] && string1[i] == string2[i])
		i++;
	return ((unsigned char)string1[i] - (unsigned char)string2[i]);
}
