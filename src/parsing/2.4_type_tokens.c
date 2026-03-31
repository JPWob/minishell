/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2.4_type_tokens.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:28:55 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:29:29 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	type_tokens(t_tokens *head);
void	is_word_token(t_tokens *temp);
int		check_syntax(t_tokens *head);

// NODE_WORD,         // = 0
// NODE_PIPE,         // = 1
// NODE_REDIR_IN,     // = 2    <
// NODE_REDIR_OUT,    // = 3    >
// NODE_REDIR_APPEND, // = 4    >>
// NODE_HEREDOC,      // = 5    <<
// NODE_FILENAME,     // = 6

void	type_tokens(t_tokens *head)
{
	t_tokens	*temp;

	temp = head;
	while (temp && temp->token)
	{
		if (ft_strcmp(temp->token, "|") == 0)
			temp->type = 1;
		else if (ft_strcmp(temp->token, "<") == 0)
			temp->type = 2;
		else if (ft_strcmp(temp->token, ">") == 0)
			temp->type = 3;
		else if (ft_strcmp(temp->token, ">>") == 0)
			temp->type = 4;
		else if (ft_strcmp(temp->token, "<<") == 0)
			temp->type = 5;
		else
		{
			is_word_token(temp);
		}
		temp = temp->next;
	}
}

void	is_word_token(t_tokens *temp)
{
	if (!temp->token[0])
	{
		if (temp->prev)
			temp->prev->next = temp->next;
		if (temp->next)
			temp->next->prev = temp->prev;
		free(temp->token);
		free(temp);
		return ;
	}
	if (temp->prev && (temp->prev->type == 2 || temp->prev->type == 3
			|| temp->prev->type == 4 || temp->prev->type == 5))
		temp->type = 6;
	else
		temp->type = 0;
}

int	check_syntax(t_tokens *head)
{
	t_tokens	*t;

	t = head;
	while (t && t->token)
	{
		if (t->type == 1)
		{
			if (!t->prev)
				return (error_syntax());
			if (!t->next)
				return (error_syntax());
		}
		else if (t->type == 2 || t->type == 3 || t->type == 4 || t->type == 5)
		{
			if (!t->next)
				return (error_syntax());
			if (t->next->type != 6)
				return (error_syntax());
		}
		t = t->next;
	}
	return (0);
}
