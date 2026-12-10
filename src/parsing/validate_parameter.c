/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_parameter.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:17:47 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:48 by yhanniou         ###   ########.fr       */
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
