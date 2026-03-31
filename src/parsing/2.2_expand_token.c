/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2.2_expand_token.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:16:18 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:25:58 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	expand_token(t_tokens *current, t_shell *shell);
int		find_var(t_tokens *current, t_shell *shell, size_t i);
void	no_var_found(t_tokens *current, size_t start, int len, size_t *i);
void	var_found(t_tokens *current, size_t start, size_t *i, t_env *temp);
size_t	get_var_len(t_tokens *current, size_t *i);

void	expand_token(t_tokens *current, t_shell *shell)
{
	int	i;

	i = 0;
	if (current->quote == '\'')
		return ;
	if (current->prev && current->prev->token
		&& !ft_strcmp(current->prev->token, "<<"))
		return ;
	while (current->token && current->token[i])
	{
		while (current->token && current->token[i] == '$')
		{
			if (current->token[i + 1] == '?')
			{
				i = expand_exit_status(current, i);
			}
			else
				i = find_var(current, shell, i + 1);
		}
		i++;
	}
}

int	find_var(t_tokens *current, t_shell *shell, size_t i)
{
	t_env	*temp;
	size_t	start;

	start = i;
	current->len = get_var_len(current, &i);
	if (current->len == 0)
		return (i);
	temp = shell->env;
	while (temp)
	{
		if (ft_strlen(temp->key) == (size_t)current->len
			&& ft_strncmp(temp->key, current->token + start, current->len) == 0)
			break ;
		temp = temp->next;
	}
	if (!temp)
		no_var_found(current, start, current->len, &i);
	else
		var_found(current, start, &i, temp);
	return (i);
}

void	no_var_found(t_tokens *current, size_t start, int len, size_t *i)
{
	char	*new_token;
	int		ori_to_len;

	ori_to_len = ft_strlen(current->token);
	if (ori_to_len - len - 1 == 0)
	{
		current->token = NULL;
		return ;
	}
	new_token = malloc(sizeof(char) * (ori_to_len - len + 1));
	if (!new_token)
		exit(EXIT_FAILURE);
	ft_strlcpy(new_token, current->token, start - 1 + 1);
	ft_strcpy(new_token + start - 1, current->token + start + len);
	*i = start - 1;
	free(current->token);
	current->token = new_token;
	return ;
}

void	var_found(t_tokens *current, size_t start, size_t *i, t_env *temp)
{
	char	*new_token;
	int		new_len;
	int		value;
	int		len;

	len = current->len;
	value = ft_strlen(temp->value);
	new_len = ft_strlen(current->token) + value;
	new_token = malloc(sizeof(char) * (new_len - (len + 1) + 1));
	if (!new_token)
		exit(EXIT_FAILURE);
	ft_strlcpy(new_token, current->token, start);
	ft_strlcpy(new_token + start - 1, temp->value, value + 1);
	ft_strcpy(new_token + start - 1 + value, current->token + start + len);
	*i = start - 1 + len;
	free(current->token);
	current->token = new_token;
	return ;
}

size_t	get_var_len(t_tokens *current, size_t *i)
{
	size_t	len;

	len = 0;
	if (current->token[*i] && (ft_isalpha(current->token[*i])
			|| current->token[*i] == '_'))
	{
		while (current->token[*i] && (ft_isalpha(current->token[*i])
				|| ft_isdigit(current->token[*i]) || current->token[*i] == '_'))
		{
			(*i)++;
			len++;
		}
	}
	return (len);
}
