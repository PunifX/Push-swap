/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:26:21 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/28 10:41:07 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/push_swap.h"

int ft_atoi(char *s)
{
    int i = 0;
    int sign =  0;
    long res = 0;
    if (is_valid_para(s))
        return (error_handler());
    while (s[i] == ' ' || (i >= 9 && i <= 13))
        i++;
    if (s[i] == '+' || s[i] == '-')
    {
        if (s[i] == '-')
            sign = 1;
        i++;
    }
    while (s[i] >= '0' && s[i] <= '9')
    {
        res = (res * 10) + s[i] - '0';
        i++;
    }
    if (res > INT_MAX || res < INT_MIN)
        return (error_handler());
    if (sign)
        return (res * -1);
    return (res);
}