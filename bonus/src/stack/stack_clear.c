/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_clear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:09:21 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:09:21 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/bonus.h"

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
