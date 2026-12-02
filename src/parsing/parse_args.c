/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:09:42 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/29 10:53:09 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int error_handler(t_error *error)
{
    ft_printf("Error\n");
    error->is_error = 1;
    return (error->is_error);
}