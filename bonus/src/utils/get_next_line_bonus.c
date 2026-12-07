/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhanniou <yhanniou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 09:14:43 by yhanniou          #+#    #+#             */
/*   Updated: 2026/11/18 16:22:14 by yhanniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap_bonus.h"

static int	ft_loop_add_content_to_list(char *buffer, t_list **head, int fd)
{
	ssize_t	bytes;

	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes == 0)
	{
		free(buffer);
		return (1);
	}
	if (bytes < 0)
	{
		free(buffer);
		ft_lstclear(head);
		return (1);
	}
	buffer[bytes] = '\0';
	ft_listadd(head, buffer);
	if (!*head)
	{
		free(buffer);
		return (1);
	}
	if (ft_strchr(buffer, '\n') == -1)
		return (0);
	free(buffer);
	return (1);
}

static char	*ft_get_nl(t_list *head)
{
	char	*pointer;
	char	*buffer;
	ssize_t	index;

	pointer = ft_list_to_string(head);
	if (!pointer)
		return (NULL);
	index = ft_strchr(pointer, '\n');
	if (index == -1)
		index = ft_strchr(pointer, '\0');
	else
		index++;
	buffer = ft_strdup(pointer, index);
	free(pointer);
	return (buffer);
}

static void	ft_fill_data(t_list **head, int fd)
{
	char	*buffer;

	if (*head && ft_strchr((*head)->content, '\n') != -1)
		return ;
	buffer = malloc(sizeof(char) * (size_t)BUFFER_SIZE + 1);
	if (!buffer)
	{
		ft_lstclear(head);
		return ;
	}
	while (1)
	{
		if (ft_loop_add_content_to_list(buffer, head, fd) == 1)
			return ;
	}
}

static void	ft_trim_list(t_list **head)
{
	char	*pointer;
	ssize_t	index;

	pointer = ft_list_to_string(*head);
	ft_lstclear(head);
	if (!pointer)
		return ;
	index = ft_strchr(pointer, '\n');
	if (index == -1 || pointer[++index] == '\0')
	{
		free(pointer);
		return ;
	}
	ft_listadd(head, pointer + index);
	free(pointer);
	return ;
}

char	*get_next_line(int fd)
{
	static t_list	*head;
	char			*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	ft_fill_data(&head, fd);
	if (head == NULL)
		return (NULL);
	next_line = ft_get_nl(head);
	if (!next_line)
	{
		ft_lstclear(&head);
		return (next_line);
	}
	ft_trim_list(&head);
	return (next_line);
}
