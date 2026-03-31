/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:10:57 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/12 16:15:35 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	clean_free(t_shell *shell);
void	free_token_list(t_tokens *token);
void	free_env(t_env *env);
void	free_redirections(t_red *red);
void	free_ast(t_ast *ast);

void	clean_free(t_shell *shell)
{
	if (shell)
	{
		if (shell->env)
			free_env(shell->env);
		if (shell->ast)
		{
			free_ast(shell->ast);
		}
		free(shell);
	}
	rl_clear_history();
}

void	free_token_list(t_tokens *token)
{
	t_tokens	*tmp;

	while (token)
	{
		tmp = token->next;
		if (token->token)
		{
			free(token->token);
			token->token = NULL;
		}
		free(token);
		token = tmp;
	}
}

void	free_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		free(env->key);
		free(env->value);
		tmp = env->next;
		free(env);
		env = tmp;
	}
}

void	free_redirections(t_red *red)
{
	t_red	*tmp;

	while (red)
	{
		if (red->type == 5)
		{
			unlink(red->filename);
		}
		if (red->filename)
			free(red->filename);
		tmp = red->next;
		free(red);
		red = tmp;
	}
}

void	free_ast(t_ast *ast)
{
	int	i;

	if (!ast)
		return ;
	if (ast->left)
		free_ast(ast->left);
	if (ast->right)
		free_ast(ast->right);
	i = 0;
	if (ast->argv)
	{
		while (ast->argv[i])
		{
			free(ast->argv[i]);
			ast->argv[i] = NULL;
			i++;
		}
		free(ast->argv);
		ast->argv = NULL;
	}
	if (ast->redirections)
		free_redirections(ast->redirections);
	free(ast);
}
