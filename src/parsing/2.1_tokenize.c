/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2.1_tokenize.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:07 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:16:09 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	tokenize(char *input, t_tokens *head, t_shell *shell);
int		quoted_token(char *input, t_tokens *current, int i);
int		unquoted_token(char *input, t_tokens *current, int i);
int		check_meta_char(t_tokens **current, char *input, int i);
void	dynamic_token(t_tokens *current, char *str);

void	tokenize(char *input, t_tokens *head, t_shell *shell)
{
	t_tokens	*current;
	int			i;

	current = head;
	i = 0;
	while (input[i])
	{
		while (input[i] == ' ')
			i++;
		if (!input[i])
			break ;
		if (current->token != NULL)
			current = add_token(current);
		while (input[i] && input[i] != ' ')
		{
			if (input[i] == '"' || input[i] == '\'')
				i = quoted_token(input, current, i);
			else
			{
				i = check_meta_char(&current, input, i);
				i = unquoted_token(input, current, i);
			}
			expand_token(current, shell);
		}
	}
}

int	check_meta_char(t_tokens **current, char *input, int i)
{
	char	tmp[3];

	if (is_meta_char(input, tmp, i))
	{
		if ((*current)->token)
			*current = add_token(*current);
		(*current)->token = ft_strdup(tmp);
		if (!tmp[1])
			i++;
		else
			i = i + 2;
		while (input[i] == ' ')
			i++;
		if (input[i])
			*current = add_token(*current);
	}
	return (i);
}

int	quoted_token(char *input, t_tokens *current, int i)
{
	int	start;

	current->quote = input[i++];
	start = i;
	if (current->quote == '\'')
		while (input[i] && input[i] != '\'')
			i++;
	else if (current->quote == '"')
		while (input[i] && input[i] != '"')
			i++;
	if (!input[i])
	{
		return (start);
	}
	current->len = i - start;
	dynamic_token(current, input + start);
	return (i + 1);
}

int	unquoted_token(char *input, t_tokens *current, int i)
{
	int		start;
	char	tmp[3];

	start = i;
	while (input[i])
	{
		if ((input[i] == '"' || input[i] == '\'' || input[i] == ' '))
			break ;
		if (is_meta_char(input, tmp, i))
		{
			if (i - start >= 1)
			{
				break ;
			}
			return (i);
		}
		i++;
	}
	current->len = i - start;
	dynamic_token(current, input + start);
	return (i);
}

void	dynamic_token(t_tokens *current, char *str)
{
	char	*new;
	char	*dest;
	int		old_len;

	if (!(current->token))
	{
		current->token = (char *)malloc(sizeof(char) * current->len + 1);
		if (!current->token)
			exit(EXIT_FAILURE);
		dest = current->token;
	}
	else
	{
		old_len = ft_strlen(current->token);
		new = malloc(sizeof(char) * (old_len + current->len + 1));
		if (!new)
			exit(EXIT_FAILURE);
		ft_strlcpy(new, current->token, old_len + 1);
		free(current->token);
		current->token = new;
		dest = current->token + old_len;
	}
	ft_strlcpy(dest, str, current->len + 1);
}
