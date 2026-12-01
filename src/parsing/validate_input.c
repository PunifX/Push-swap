/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 23:27:24 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/01 16:39:17 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int is_valid_para(char *s)
{
    int i = 0;
    if (s[i] == '\0')
        return (1);
    if (s[i] == '-' || s[i] == '+')
        i++;
    while (s[i] != '\0')
    {
        if (!(s[i] >= '0' && s[i] <= '9'))
            return (1);
        i++;
    }
    return (0);
}

int has_duplicate(t_stack *stack_a, t_error *error, int value)
{
    int i;
    t_node *curr;
    
    i = 0;
    curr = stack_a->head;
    while (i < stack_a->size)
    {
        if (curr->value == value)
            {
                return (error_handler(error));
            }
        curr = curr->next;
        i++;
    }
    return (0);
}