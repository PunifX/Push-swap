/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:15:55 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 15:15:55 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int push_node(t_data *data, char *arg)
{
    t_node *node;
    int num;

    num = ft_atoi(arg, &data->error);
    if (data->error.is_error)
        return (-1);
    if (has_duplicate(&data->stack_a, &data->error, num))
        return (-1);
    node = create_node(num);
    if (!node)
        return (-1);
    insert_at_tail(&data->stack_a, node);
    return (0);
}

static int parse_args(t_data *data, char *argv)
{
    char **pointer;
    int j;

    pointer = ft_split(argv, ' ');
    if (!pointer)
        return (-1);
    if (!pointer[0])
    {
        freeing_memory(pointer);
        return (-1);
    }
    j = 0;
    while (pointer[j])
    {
        if (!(ft_validate_param(pointer[j], &data->param)) && push_node(data, pointer[j]) == -1)
        {
            freeing_memory(pointer);
            return (-1);
        }
        j++;
    }
    freeing_memory(pointer);
    return (0);
}

int parse_input(t_data *data, int argc, char **argv)
{
    int i;

    i = 1;
    while (i < argc)
    {
        if (parse_args(data, argv[i]) == -1)
            return (-1);
        i++;
    }
    return (0);
}