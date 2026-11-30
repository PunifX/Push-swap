/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:26:49 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/30 09:26:00 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"
#include <stdio.h>

void print_lst(t_stack *stack_a)
{
    int i;
    t_node *curr;
    
    i = 0;
    curr = stack_a->head;
    ft_printf("stack size : %d\n" , stack_a->size);
    while (i < stack_a->size)
    {
        ft_printf("lst data: %d\n" , curr->value);
        curr = curr->next;
        i++;
    }
}

int main(int argc, char **argv)
{
    if (argc == 1)
        return (0);
    int i = 1;
    int num;
    t_ops ops;
    t_stack stack_a;
    t_stack stack_b;
    t_error error;
    error.is_error = 0;
    stack_a.head = NULL;
    stack_a.size = 0;
    stack_b.head = NULL;
    stack_b.size = 0;
    t_node *node = NULL;
    while (i <=  argc - 1)
    {
        if (stack_a.size == 0)
        {
            num = ft_atoi(argv[i], &error);
            if (error.is_error)
                return (-1);
            node = create_node(num);
            insert_at_head(&stack_a, node);
            i++;
        }
        if (i > argc - 1)
            break ;
        num = ft_atoi(argv[i], &error);
        if (error.is_error)
            return (-1);
        t_node *new_node = create_node(num);
        if (has_duplicate(&stack_a, num))
        {
            ft_printf("has duplicate\n");
            return (error_handler(&error));
        }
        insert_at_tail(&stack_a , new_node);
        i++;
    }
    float disorder = compute_disorder(&stack_a);
    printf("disorder of stack a is : %f\n" , disorder);
    insertion_sort(&stack_a, &stack_b, &ops);
    print_lst(&stack_a);
    return (0);

}