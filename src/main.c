/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:26:49 by atatbat           #+#    #+#             */
/*   Updated: 2026/12/03 01:05:52 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static  void	print_lst(t_stack *stack_a)
{
	int		i;
	t_node	*curr;

	i = 0;
	curr = stack_a->head;
	while (i < stack_a->size)
	{
		ft_printf("lst data: %d\n", curr->value);
		curr = curr->next;
		i++;
	}
}
/* static  void    ft_sort()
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
    
}*/

int	main(int argc, char **argv)
{
	// float	disorder;

	if (argc <= 1)
		return (0);

        // execve("./push_swap", argv, envp);
        // return (1);                // only reached if execve failed
    // } someone could make the program fail if we dont check  == 0

    //  cc test_argc0.c -o test_argc0
    //     ./test_argc0
    // */   
    int i = 1;
    int j = 0;
    int num;
    t_ops ops;
    t_stack stack_a;
    t_stack stack_b;
    t_param param;
    t_error error;
    t_rot rot;
    t_node *node;
    char **pointer;

	stack_setup(&stack_a);
	stack_setup(&stack_b);
    ops_setup(&ops);
	init_param(&param);
    error.is_error = 0;
	while (i <= argc - 1)
	{
		pointer = ft_split(argv[i], ' ');
		if (!pointer)
		{
			stack_clear(&stack_a);
			ft_printf("error");
			return (-1);
		}
		j = 0;
		while (pointer[j])
		{
			if (ft_validate_param(pointer[j], &param))
				j++;
			if (!pointer[j])
				break ;
			num = ft_atoi(pointer[j], &error);
			if (error.is_error)
			{
				freeing_memory(pointer);
				stack_clear(&stack_a);
				return (-1);
			}
			node = create_node(num);
			if (has_duplicate(&stack_a, &error, num))
			{
				freeing_memory(pointer);
				stack_clear(&stack_a);
				return (-1);
			}
			insert_at_tail(&stack_a, node);
			j++;
		}
		freeing_memory(pointer);
		i++;
	}
	// if (!stack_a.head)
	// 	return (0);
    // disorder = compute_disorder(&stack_a);
    // pct = (int)(disorder * 10000 + 0.5);   // 0.4217 -> 4217 ||  "[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10
	// if (param.bench)
	// {
    //     if (disorder == 0)
    //     {
    //         stack_clear(&stack_a);
    //         stack_clear(&stack_b);
    //         return (0);
    //     }
    //     if (param.adaptive)
    //     {
    //         if (disorder < 0.2)
    //             insertion_sort(&stack_a, &stack_b, &ops,&rot);
    //         if (disorder >= 0.2 && disorder < 0.5)
    //             merge_sort(&stack_a, &stack_b, &ops);
    //         else if (disorder >= 0.5)
    //             radix_sort(&stack_a, &stack_b, &ops);
    //         ft_printf("[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10);
    //         if (disorder < 0.2)
    //             ft_printf("[bench]: strategy: adaptive / O(n²)\n");
    //         else if (disorder >= 0.2 && disorder < 0.5)
    //             ft_printf("[bench]: strategy: adaptive / O(n√n)\n");
    //         else if (disorder >= 0.5)
    //             ft_printf("[bench]: strategy: adaptive / O(nlog(n))\n");
    //         ft_printf("[bench]: total_ops: %d\n",(ops.pa + ops.pb + ops.ra + ops.rb + ops.rr +
    //                 ops.rra + ops.rrb + ops.rrr + ops.sa + ops.sb + ops.ss));
    //         ft_printf("[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",ops.sa,ops.sb,ops.ss,ops.pa,ops.pb);
    //         ft_printf("[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",ops.ra,ops.rb,ops.rr,ops.rra,ops.rrb,ops.rrb,ops.rrr);  
    //     }
    //     else if(param.simple)
    //     {
    //         insertion_sort(&stack_a, &stack_b, &ops,&rot);
    //         ft_printf("[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10);
    //         ft_printf("[bench]: strategy: simple /  O(n²)\n");
    //         ft_printf("[bench]: total_ops: %d\n",(ops.pa + ops.pb + ops.ra + ops.rb + ops.rr +
    //                 ops.rra + ops.rrb + ops.rrr + ops.sa + ops.sb + ops.ss));
    //         ft_printf("[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",ops.sa,ops.sb,ops.ss,ops.pa,ops.pb);
    //         ft_printf("[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",ops.ra,ops.rb,ops.rr,ops.rra,ops.rrb,ops.rrb,ops.rrr);
    //     }        
    //     else if(param.medium)
    //     {
    //         merge_sort(&stack_a, &stack_b, &ops);
    //         ft_printf("[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10);
    //         ft_printf("[bench]: strategy: medium /  O(n√n)\n");
    //         ft_printf("[bench]: total_ops: %d\n",(ops.pa + ops.pb + ops.ra + ops.rb + ops.rr +
    //                 ops.rra + ops.rrb + ops.rrr + ops.sa + ops.sb + ops.ss));
    //         ft_printf("[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",ops.sa,ops.sb,ops.ss,ops.pa,ops.pb);
    //         ft_printf("[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",ops.ra,ops.rb,ops.rr,ops.rra,ops.rrb,ops.rrb,ops.rrr);
    //     }
    //     else if(param.complex)
    //     {
    //         radix_sort(&stack_a, &stack_b, &ops);
    //         ft_printf("[bench]: disorder: %d.%d%d%%\n""", pct / 100, (pct / 10) % 10, pct % 10);
    //         ft_printf("[bench]: strategy: complex / O(nlog(n))\n");
    //         ft_printf("[bench]: total_ops: %d\n",(ops.pa + ops.pb + ops.ra + ops.rb + ops.rr +
    //                 ops.rra + ops.rrb + ops.rrr + ops.sa + ops.sb + ops.ss));
    //         ft_printf("[bench]: sa: %d sb: %d ss: %d pa: %d pb: %d \n",ops.sa,ops.sb,ops.ss,ops.pa,ops.pb);
    //         ft_printf("[bench]: ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d \n",ops.ra,ops.rb,ops.rr,ops.rra,ops.rrb,ops.rrb,ops.rrr);  
    //     }

    // }
    // if (is_stack_sorted(&stack_a))
    // {
    //     stack_clear(&stack_a);
    //     return (-1);
    // }
    // disorder = compute_disorder(&stack_a);
    // ft_printf("disorder of stack a is : %f\n" , disorder);
    // if (param.adaptive == 1)
    //     printf("adaptive\n");
    // else if (param.simple == 1)
    // {
    //     insertion_sort(&stack_a, &stack_b, &ops);
    //     print_lst(&stack_a);
    // }
    // else if (param.medium == 1)
    //     printf("medium\n");
    // else if (param.complex == 1)
    //     printf("complex\n");
    // if (param.bench == 1)
    //     printf("bench:\n test test\n");
    // stack_clear(&stack_a);
    // stack_clear(&stack_b);

    // print_lst(&stack_a);
    // if (!stack_a.head)
    //     return (0);
    // if (param.adaptive == 1)
    // {
    //     disorder = compute_disorder(&stack_a);
    //     if (param.bench == 1)
    //     {
    //         close(1);
    //         if (disorder < 0.2)
    //             insertion_sort(&stack_a, &stack_b, &ops, &rot);
    //         if (disorder >= 0.2 && disorder < 0.5)
    //             printf("medium\n");
    //         else if (disorder >= 0.5)
    //             insertion_sort(&stack_a, &stack_b, &ops , &rot);
    //         dprintf(2,"[bench]: disorder: %.2f%%\n", disorder * 100);
    //         if (disorder < 0.2)
    //             dprintf(2,"[bench]: strategy: complex / O(n²)\n");
    //         else if (disorder >= 0.2 && disorder < 0.5)
    //             dprintf(2,"[bench]: strategy: complex / O(n√n)\n");
    //         else if (disorder >= 0.5)
    //             dprintf(2,"[bench]: strategy: complex / O(nlog(n))\n");
    //         dprintf(2,"[bench]: total_ops:.. \n");
    //         dprintf(2,"[bench]: sa:.. \n");
    //         dprintf(2,"[bench]: ra:.. \n");
    //     }
    //     if (disorder < 0.2)
    //         insertion_sort(&stack_a, &stack_b, &ops, &rot);
    //     if (disorder >= 0.2 && disorder < 0.5)
    //         printf("medium\n");
    //     else if (disorder >= 0.5)
    //         insertion_sort(&stack_a, &stack_b, &ops, &rot);
    //     stack_clear(&stack_a);
    //     stack_clear(&stack_b);
    //     return 0;
    // }
    // else if (param.simple == 1)
    //     insertion_sort(&stack_a, &stack_b, &ops, &rot);
    // else if (param.medium == 1)
    //     printf("medium\n");
    // else if (param.complex == 1)
    //     radix_sort(&stack_a, &stack_b, &ops);

    merge_sort(&stack_a, &stack_b, &ops);
    // print_lst(&stack_a);
    stack_clear(&stack_a);
    stack_clear(&stack_b);
    return (0);
}
