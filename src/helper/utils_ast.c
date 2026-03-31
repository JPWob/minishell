/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:11:40 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:12:06 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void		add_red_node(t_red **head, t_tokens *to, int fd);
t_ast		*new_ast_node(int type);
t_tokens	*getlast_token(t_tokens *head);
t_red		*getlast_red(t_red *head);

void	add_red_node(t_red **head, t_tokens *to, int fd)
{
	t_red	*last;
	t_red	*new;

	new = malloc(sizeof(t_red));
	if (!new)
		exit(EXIT_FAILURE);
	new->type = to->type;
	new->filename = ft_strdup(to->next->token);
	new->fd_del = fd;
	new->next = NULL;
	if (!*head)
	{
		*head = new;
		return ;
	}
	last = getlast_red(*head);
	last->next = new;
	return ;
}

t_ast	*new_ast_node(int type)
{
	t_ast	*new;

	new = malloc(sizeof(t_ast));
	if (!new)
		exit(EXIT_FAILURE);
	new->left = NULL;
	new->right = NULL;
	new->redirections = NULL;
	new->argv = NULL;
	new->type = type;
	return (new);
}

t_tokens	*getlast_token(t_tokens *head)
{
	t_tokens	*tmp;

	tmp = head;
	if (tmp == NULL)
	{
		return (NULL);
	}
	while (tmp->next != NULL)
	{
		tmp = tmp->next;
	}
	return (tmp);
}

t_red	*getlast_red(t_red *head)
{
	t_red	*tmp;

	tmp = head;
	if (!tmp)
	{
		return (NULL);
	}
	while (tmp && tmp->next)
	{
		tmp = tmp->next;
	}
	return (tmp);
}
