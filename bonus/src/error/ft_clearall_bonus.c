/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_clearall_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:08:46 by yhanniou          #+#    #+#             */
/*   Updated: 2026/12/05 09:08:46 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

int	ft_clearall(char **pointer, t_stack *stack_a)
{
	freeing_memory(pointer);
	stack_clear(stack_a);
	return (-1);
}
