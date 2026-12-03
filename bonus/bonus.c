#include "include/bonus.h"
// static  void	print_lst(t_stack *stack_a)
// {
// 	int		i;
// 	t_node	*curr;

// 	i = 0;
// 	curr = stack_a->head;
// 	while (i < stack_a->size)
// 	{
// 		ft_printf("lst data: %d\t,rank for radix:%d \n", curr->value, curr->rank);
// 		curr = curr->next;
// 		i++;
// 	}
// 	return ;
// }

int	main(int argc, char **argv)
{
	float	disorder;
    int		i = 1;
    int		j = 0;
    int		num;
    t_stack	stack_a;
    t_stack	stack_b;
    t_error	error;
    char	**pointer;
    t_node	*node = NULL;
    char    *line;

	if (argc <= 1)
		return (-1);
	ft_setup(&stack_a);
	ft_setup(&stack_b);
    error.is_error = 0;
	while (i <= argc - 1)
	{
		pointer = ft_split(argv[i], ' ');
		if (!pointer || !pointer[0])
		{
			if (pointer)
				freeing_memory(pointer);
			stack_clear(&stack_a);
			write(2,"Error\n",6);
			return (-1);
		}
		j = 0;
		while (pointer[j])
		{
			if (ft_validate_param(pointer[j]))
			{
                freeing_memory(pointer);
				stack_clear(&stack_a);
                write(2,"Error\n",6);
				return (-1);    
            }
			if (!pointer[j])
				break ;
			num = ft_atoi(pointer[j], &error);
			if (error.is_error)
			{
				freeing_memory(pointer);
				stack_clear(&stack_a);
				return (-1);
			}
			if (has_duplicate(&stack_a, &error, num))
			{
				freeing_memory(pointer);
				stack_clear(&stack_a);
				return (-1);
			}
			node = create_node(num);
			insert_at_tail(&stack_a, node);
			j++;
		}
		freeing_memory(pointer);
		i++;
	}
	if (!stack_a.head)
		return (0);
    while((line = get_next_line(0)))
    {
		if (!ft_sort(&stack_a,&stack_b,line))
		{
			free(line); 
			stack_clear(stack_a);
			stack_clear(stack_b);
			write(2, "Error\n", 6);
			return (1);
		}
		free(line); 
    }
	free(line);
	disorder = compute_disorder(&stack_a);
	//ft_printf("%d\n",(int)disorder);
	//ft_printf("%d\n",(int)stack_b.size);
	if (disorder == 0 && !stack_b.size)
		ft_printf("OK\n");
	else
		ft_printf("KO\n");
    //print_lst(&stack_a);
    stack_clear(&stack_a);
    stack_clear(&stack_b);
    return (0);
}