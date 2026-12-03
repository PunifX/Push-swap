/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_flags.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:43:56 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 12:43:56 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	init_flags(t_param *param)
{
	param->adaptive = 1;
	param->complex = 0;
	param->medium = 0;
	param->simple = 0;
	param->bench = 0;
}