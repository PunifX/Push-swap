/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 10:46:58 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/18 16:21:22 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

ssize_t	ft_strchr(char *content, char c)
{
	ssize_t	index;

	index = 0;
	if (!content)
		return (-1);
	while (content[index])
	{
		if (content[index] == c)
			return (index);
		index++;
	}
	if (content[index] == c)
		return (index);
	return (-1);
}

char	*ft_strdup(char *content, ssize_t n)
{
	ssize_t	size;
	char	*pointer;

	size = 0;
	while (content[size] && size < n)
		size++;
	pointer = malloc(sizeof(char) * (size + 1));
	if (!pointer)
		return (NULL);
	pointer[size] = '\0';
	size = 0;
	while (content[size] && size < n)
	{
		pointer[size] = content[size];
		size++;
	}
	return (pointer);
}

void	ft_listadd(t_list **head, char *content)
{
	t_list	*node;
	ssize_t	len;

	node = malloc(sizeof(t_list));
	if (!node)
	{
		ft_lstclear(head);
		return ;
	}
	len = ft_strchr(content, '\0');
	node->content = ft_strdup(content, len);
	if (!node->content)
	{
		free(node);
		ft_lstclear(head);
		return ;
	}
	node->next = NULL;
	while (*head)
		head = &(*head)->next;
	*head = node;
}

void	ft_lstclear(t_list **head)
{
	t_list	*temp;

	temp = *head;
	while (*head)
	{
		temp = (*head)->next;
		free((*head)->content);
		free(*head);
		*head = temp;
	}
}

char	*ft_list_to_string(t_list *head)
{
	ssize_t	total;
	t_list	*temp;
	char	*pointer;
	ssize_t	jindex;

	total = 0;
	temp = head;
	while (temp)
	{
		total += ft_strchr(temp->content, '\0');
		temp = temp->next;
	}
	pointer = malloc(sizeof(char) * (total + 1));
	if (!pointer)
		return (NULL);
	pointer[total] = '\0';
	total = 0;
	while (head)
	{
		jindex = 0;
		while ((head->content)[jindex])
			pointer[total++] = (head->content)[jindex++];
		head = head->next;
	}
	return (pointer);
}
