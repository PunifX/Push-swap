/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 09:39:49 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/27 23:15:47 by atatbat          ###   ########.fr       */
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

int     ft_strcmp(char  *src,char   *dest);
int     ft_atoi(char    *str);
int     has_duplicate(t_stack *stack_a);
int	ft_printf(const char *format, ...);
int	ft_putchar(char Char);
int	ft_putnmbr(long number, char Char);
int	ft_putstr(char *String);
int	ft_putnmbr_base(unsigned long number, char Char);

#endif
