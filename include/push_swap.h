/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 09:39:49 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/28 13:42:54 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
#define PUSH_SWAP_H
#include "ft_printf.h"

# include <limits.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
    int value;
    struct s_node *next;
    struct s_node *prev;
} t_node;

typedef struct s_stack
{
    t_node *head;
    int size;
} t_stack;

typedef struct s_ops
{
    int sa;
    int sb;
    int ss;
    int pa;
    int pb;
    int ra;
    int rb;
    int rr;
    int rra;
    int rrb;
    int rrr;
} t_ops;

int     ft_strcmp(char  *src,char   *dest);
int     ft_atoi(char    *str);
int is_valid_para(char *s);
int has_duplicate(t_stack *stack_a, int value);
int error_handler();
int	ft_printf(const char *format, ...);
int	ft_putchar(char Char);
int	ft_putnmbr(long number, char Char);
int	ft_putstr(char *String);
float compute_disorder(t_stack *stack);
int rra(t_stack *stack_a, t_ops *ops, int nb_rev_rotation);
int rrb(t_stack *stack_b, t_ops *ops, int nb_rev_rotation);
int rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_rev_rotation);
int ra(t_stack *stack_a, t_ops *ops, int nb_rotate);
int rb(t_stack *stack_b, t_ops *ops, int nb_rotate);
int rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops, int nb_rotate);

#endif
