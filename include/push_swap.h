/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 09:39:49 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/08 17:19:13 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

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
typedef struct s_data
{
	t_stack			stack_a;
	t_stack			stack_b;
	t_ops			ops;
	t_param			param;
	t_error			error;
}					t_data;

int					disorder_zero(float disorder, t_data *data);
void				stack_setup(t_stack *stack);
void				freeing_memory(char **arr);
void				stack_clear(t_stack *stack);
int					ft_strcmp(const char *src, const char *dest);
int					ft_atoi(char *str, t_error *error);
int					is_numbers_valid(char *s);
int					has_duplicate(t_stack *stack_a, t_error *error, int value);
int					error_handler(t_error *error);
int					ft_dprintf(int fd, const char *format, ...);
int					ft_putchar(char Char, int fd);
int					ft_putnmbr(long number, char Char, int fd);
int					ft_putstr(char *String, int fd);
size_t				ft_strlcpy(char *dest, const char *src, size_t size);
float				compute_disorder(t_stack *stack);
int					rra(t_stack *stack_a, t_ops *ops, int nb_rev_rotation);
int					rrb(t_stack *stack_b, t_ops *ops, int nb_rev_rotation);
int					rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops,
						int nb_rev_rotation);
int					ra(t_stack *stack_a, t_ops *ops, int nb_rotate);
int					rb(t_stack *stack_b, t_ops *ops, int nb_rotate);
int					rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops,
						int nb_rotate);
int					pa(t_stack *stack_b, t_stack *stack_a, t_ops *ops,
						int nb_pushs);
int					pb(t_stack *stack_a, t_stack *stack_b, t_ops *ops,
						int nb_pushs);
int					ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops,
						int nb_swaps);
int					sb(t_stack *stack_b, t_ops *ops, int nb_swaps);
int					sa(t_stack *stack_a, t_ops *ops, int nb_swaps);
int					find_smallest_value_stack_a(t_stack *stack_a);
int					find_target_index_stack_a(t_stack *stack_a, int val);
int					find_target_index_stack_b(t_stack *stack_b, int val);
void				sort_three(t_stack *stack_a, t_ops *ops);
void				insert_at_tail(t_stack *stack_a, t_node *node);
t_node				*create_node(int value);
int					insertion_sort(t_stack *stack_a, t_stack *stack_b,
						t_ops *ops);
char				**ft_split(char const *s, char c);
int					ft_validate_param(char *content, t_param *param);
void				init_flags(t_param *param);
void				radix_sort(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void				rank_assign(t_stack *stack_a);
void				ops_setup(t_ops *ops);
int					is_stack_sorted(t_stack *stack_a);
void				handle_ops_a(t_stack *stack_a, t_ops *ops, int target_idx);
void				handle_ops_b(t_stack *stack_b, t_ops *ops, int target_idx);
void				init_error(t_error *error);
void				run_sort(t_data *data);
void				run_sort_adaptive(t_data *data, float disorder);
int					parse_input(t_data *data, int argc, char **argv);
void				print_bench(t_data *data, float disorder);
void				chunk_based_sort(t_data *data);
void 				sort_five(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
#endif
