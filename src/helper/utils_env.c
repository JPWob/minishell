/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:12:40 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 12:12:46 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

t_env	*create_env_list(char **envp);
t_env	*new_env_node(char *envp);
void	add_env_node(t_env **env, t_env *node);

t_env	*create_env_list(char **envp)
{
	t_env	*env;
	t_env	*new;
	int		i;

	env = NULL;
	i = 0;
	while (envp[i])
	{
		new = new_env_node(envp[i]);
		add_env_node(&env, new);
		i++;
	}
	return (env);
}

t_env	*new_env_node(char *envp)
{
	t_env	*new;
	int		i;

	new = malloc(sizeof(t_env));
	if (!new)
		exit(EXIT_FAILURE);
	new->next = NULL;
	new->key = NULL;
	new->value = NULL;
	i = 0;
	while (envp[i] && envp[i] != '=')
		i++;
	new->key = ft_strndup(envp, i);
	if (!envp[i])
		new->value = NULL;
	else
		new->value = ft_strdup(envp + i + 1);
	return (new);
}

void	add_env_node(t_env **head, t_env *node)
{
	t_env	*temp;

	if (!*head)
	{
		*head = node;
		return ;
	}
	temp = *head;
	while (temp->next)
	{
		temp = temp->next;
	}
	temp->next = node;
}
