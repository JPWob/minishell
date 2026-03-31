/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2.3_exit_status.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:26:22 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 13:50:12 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	copy_before_dollar(char *new_token, t_tokens *current, size_t i)
{
	if (i > 0)
		ft_strlcpy(new_token, current->token, i + 1);
	else
		new_token[0] = '\0';
}

void	cpy_after(char *new_to, t_tokens *current, size_t i, size_t status_len)
{
	size_t	token_len;

	token_len = ft_strlen(current->token);
	if (i + 2 < token_len)
		ft_strcpy(new_to + i + status_len, current->token + i + 2);
	else
		new_to[i + status_len] = '\0';
}

size_t	expand_exit_status(t_tokens *current, size_t i)
{
	char	*status;
	char	*new_token;
	size_t	status_len;
	size_t	token_len;

	status = ft_itoa(g_exit_status);
	if (!status)
		exit(EXIT_FAILURE);
	status_len = ft_strlen(status);
	token_len = ft_strlen(current->token);
	new_token = malloc(sizeof(char) * (token_len - 2 + status_len + 1));
	if (!new_token)
	{
		free(status);
		exit(EXIT_FAILURE);
	}
	copy_before_dollar(new_token, current, i);
	ft_strcpy(new_token + i, status);
	cpy_after(new_token, current, i, status_len);
	i += status_len;
	free(current->token);
	free(status);
	current->token = new_token;
	return (i);
}
