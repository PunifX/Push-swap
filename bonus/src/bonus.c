/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:37 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:37 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/bonus.h"

static void	ft_read(t_stack *stack_a, t_stack *stack_b)
{
	float	disorder;
	char	*line;

	line = get_next_line(0);
	while ((line))
	{
		if (!ft_sort(stack_a, stack_b, line))
		{
			free(line);
			stack_clear(stack_a);
			stack_clear(stack_b);
			write(2, "Error\n", 6);
			return ;
		}
		free(line);
		line = get_next_line(0);
	}
	free(line);
	disorder = compute_disorder(stack_a);
	if (disorder == 0 && !stack_b->size)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
	return ;
}

static int	ft_node_creation_from_pointer(char **pointer, t_stack *stack_a,
		t_error *error)
{
	int		num;
	int		j;
	t_node	*node;

	num = 0;
	node = NULL;
	j = 0;
	while (pointer[j])
	{
		if (ft_validate_param(pointer[j]))
			return (ft_clearall(pointer, stack_a));
		if (!pointer[j])
			break ;
		num = ft_atoi(pointer[j], error);
		if (error->is_error)
			return (ft_clearall(pointer, stack_a));
		if (has_duplicate(stack_a, error, num))
			return (ft_clearall(pointer, stack_a));
		node = create_node(num);
		insert_at_tail(stack_a, node);
		j++;
	}
	return (1);
}

static int	ft_loop_pointer(char **pointer, t_stack *stack_a)
{
	t_error	error;

	error.is_error = 0;
	if (ft_node_creation_from_pointer(pointer, stack_a, &error) == -1)
		return (-1);
	freeing_memory(pointer);
	return (1);
}

static int	ft_loop_arg(int argc, char **argv, t_stack *stack_a)
{
	char	**pointer;
	int		i;

	i = 1;
	while (i <= argc - 1)
	{
		pointer = ft_split(argv[i], ' ');
		if (!pointer || !pointer[0])
		{
			if (pointer)
				freeing_memory(pointer);
			stack_clear(stack_a);
			write(2, "Error\n", 6);
			return (-1);
		}
		if (ft_loop_pointer(pointer, stack_a) == -1)
			return (-1);
		i++;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_stack	stack_a;
	t_stack	stack_b;

	if (argc <= 1)
		return (-1);
	ft_setup(&stack_a);
	ft_setup(&stack_b);
	if (ft_loop_arg(argc, argv, &stack_a) == -1)
		return (-1);
	if (!stack_a.head)
		return (0);
	ft_read(&stack_a, &stack_b);
	stack_clear(&stack_a);
	stack_clear(&stack_b);
	return (1);
}
