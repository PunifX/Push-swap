/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_clear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:10:13 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/10 10:17:29 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	stack_clear(t_stack *stack)
{
	t_node	*nd;

	if (!stack || !stack->size)
		return ;
	while (stack->size)
	{
		nd = stack->head->next;
		free(stack->head);
		stack->head = nd;
		stack->size--;
	}
	stack->head = NULL;
}
