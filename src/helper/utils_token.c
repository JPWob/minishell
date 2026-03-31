/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:13:51 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:13:54 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

t_tokens	*new_token_node(void);
t_tokens	*add_token(t_tokens *current);
int			is_meta_char(char *input, char *tmp, int i);

int	is_meta_char(char *input, char *tmp, int i)
{
	char	c;

	c = input[i];
	tmp[0] = input[i];
	tmp[1] = '\0';
	tmp[2] = '\0';
	if (c == '|')
		return (1);
	if (c == '>' || c == '<')
	{
		if (input[i + 1] == '>' || input[i + 1] == '<')
			tmp[1] = input[i + 1];
		return (1);
	}
	else
		return (0);
}

t_tokens	*new_token_node(void)
{
	t_tokens	*new;

	new = malloc(sizeof(t_tokens));
	if (!new)
		exit(EXIT_FAILURE);
	new->quote = '0';
	new->len = 0;
	new->token = NULL;
	new->next = NULL;
	new->prev = NULL;
	new->type = 0;
	return (new);
}

t_tokens	*add_token(t_tokens *current)
{
	current->next = new_token_node();
	current->next->prev = current;
	current = current->next;
	return (current);
}
