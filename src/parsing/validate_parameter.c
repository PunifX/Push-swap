/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_parameter.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:48:32 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 16:48:32 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static void	set_param(t_param *param, int *flag)
{
	param->complex = 0;
	param->medium = 0;
	param->simple = 0;
	param->adaptive = 0;
	*flag = 1;
}

int	ft_validate_param(char *content, t_param *param)
{
	if (!(ft_strcmp(content, "--simple")))
		set_param(param, &param->simple);
	else if (!(ft_strcmp(content, "--adaptive")))
		set_param(param, &param->adaptive);
	else if (!(ft_strcmp(content, "--medium")))
		set_param(param, &param->medium);
	else if (!(ft_strcmp(content, "--complex")))
		set_param(param, &param->complex);
	else if (!(ft_strcmp(content, "--bench")))
		param->bench = 1;
	else
		return (0);
	return (1);
}
