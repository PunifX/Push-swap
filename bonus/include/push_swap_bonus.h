/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:08:35 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:08:35 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H

# include <limits.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

# define BUFFER_SIZE 5

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_list;

typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
	int				rank;
}					t_node;

typedef struct s_stack
{
	t_node			*head;
	int				size;
}					t_stack;

typedef struct s_ops
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_ops;

typedef struct s_param
{
	int				simple;
	int				medium;
	int				complex;
	int				adaptive;
	int				bench;
}					t_param;

typedef struct s_error
{
	int				is_error;
}					t_error;

typedef struct s_rot
{
	int				(*rotate)(t_stack *, t_ops *, int);
	int				(*rev_rotate)(t_stack *, t_ops *, int);
}					t_rot;

void				ft_setup(t_stack *stack);
void				freeing_memory(char **arr);
void				stack_clear(t_stack *stack);
int					ft_atoi(char *str, t_error *error);
int					is_valid_para(char *s);
int					has_duplicate(t_stack *stack_a, t_error *error, int value);
int					error_handler(t_error *error);
int					ft_printf(const char *format, ...);
int					ft_putchar(char Char);
int					ft_putnmbr(long number, char Char);
int					ft_putstr(char *String);
float				compute_disorder(t_stack *stack);
void				rra(t_stack *stack_a);
void				rrb(t_stack *stack_b);
void				rrr(t_stack *stack_a, t_stack *stack_b);
void				ra(t_stack *stack_a);
void				rb(t_stack *stack_b);
void				rr(t_stack *stack_a, t_stack *stack_b);
void				pa(t_stack *stack_b, t_stack *stack_a);
void				pb(t_stack *stack_a, t_stack *stack_b);
void				ss(t_stack *stack_a, t_stack *stack_b);
void				sb(t_stack *stack_b);
void				sa(t_stack *stack_a);
t_node				*create_node(int value);
char				**ft_split(char const *s, char c);
int					ft_validate_param(char *content);
void				init_param(t_param *param);
void				ops_setup(t_ops *ops);
char				*get_next_line(int fd);
ssize_t				ft_strchr(char *content, char c);
char				*ft_strdup(char *content, ssize_t n);
void				ft_listadd(t_list **head, char *content);
void				ft_lstclear(t_list **head);
char				*ft_list_to_string(t_list *head);
void				insert_at_tail(t_stack *stack_a, t_node *node);
size_t				ft_strlcpy(char *dest, const char *src, size_t size);
int					is_stack_sorted(t_stack *stack_a);
int					ft_strcmp(const char *string1, const char *string2);
int					ft_sort(t_stack *stack_a, t_stack *stack_b, char *line);
int					ft_clearall(char **pointer, t_stack *stack_a);

#endif
