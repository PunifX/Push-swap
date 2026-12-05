/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_parameter.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:07 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:07 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/bonus.h"

int	ft_validate_param(char *content)
{
	if (!(ft_strcmp(content, "--simple"))
		|| !(ft_strcmp(content, "--adaptive"))
		|| !(ft_strcmp(content, "--medium"))
		|| !(ft_strcmp(content, "--complex"))
		|| !(ft_strcmp(content, "--bench")))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	else
		return (0);
}
