/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2.5_build_ast.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:33:14 by jpaselt           #+#    #+#             */
/*   Updated: 2026/03/31 21:40:06 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

t_ast		*build_ast(t_tokens *token, t_shell *shell);
t_ast		*build_ast_cmd(t_tokens *token, t_shell *shell);
t_red		*build_list_redirections(t_tokens *token, t_shell *shell);
char		**build_argv(t_tokens *token);
int			count_argc(t_tokens *token);

t_ast	*build_ast(t_tokens *token, t_shell *shell)
{
	t_ast		*pipe_node;
	t_tokens	*to;

	to = token;
	while (to)
	{
		if (to->type == 1)
		{
			if (to->prev)
				to->prev->next = NULL;
			if (to->next)
				to->next->prev = NULL;
			pipe_node = new_ast_node(NODE_PIPE);
			pipe_node->right = build_ast_cmd(to->next, shell);
			pipe_node->left = build_ast(to->prev, shell);
			free_token_list(to);
			return (pipe_node);
		}
		if (!to->prev)
			break ;
		to = to->prev;
	}
	return (build_ast_cmd(to, shell));
}

t_ast	*build_ast_cmd(t_tokens *token, t_shell *shell)
{
	t_ast	*cmd;

	if (!token->token || token->token[0] == '\0')
		return (NULL);
	cmd = new_ast_node(NODE_CMD);
	cmd->redirections = build_list_redirections(token, shell);
	cmd->argv = build_argv(token);
	return (cmd);
}

char	**build_argv(t_tokens *token)
{
	t_tokens	*to;
	char		**argv;
	int			i;

	argv = malloc(sizeof(char *) * (count_argc(token) + 1));
	if (!argv)
		exit(EXIT_FAILURE);
	to = token;
	i = 0;
	while (to)
	{
		if (to->token && to->token[0] != '\0' && to->type == 0)
		{
			argv[i++] = ft_strdup(to->token);
		}
		to = to->next;
	}
	argv[i] = NULL;
	return (argv);
}

int	count_argc(t_tokens *token)
{
	t_tokens	*to;
	int			count;

	to = token;
	count = 0;
	while (to)
	{
		if (to->type == 0)
			count++;
		to = to->next;
	}
	return (count);
}

t_red	*build_list_redirections(t_tokens *token, t_shell *shell)
{
	t_red		*red;
	t_tokens	*to;
	int			fd;

	red = NULL;
	fd = 0;
	to = token;
	while (to)
	{
		if (to->type == 5)
		{
			fd = heredoc(to->next->token, shell, token);
		}
		if (to->type == 2 || to->type == 3 || to->type == 4 || to->type == 5)
			add_red_node(&red, to, fd);
		to = to->next;
	}
	return (red);
}
