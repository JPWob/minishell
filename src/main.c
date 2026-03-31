/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:33:40 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/12 16:00:26 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

int	g_exit_status = 0;

static void	clean_free_ctrld(t_shell *shell)
{
	if (shell)
	{
		if (shell->env)
			free_env(shell->env);
		free(shell);
	}
	rl_clear_history();
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	t_shell	*shell;

	shell = prepare_shell(argc, argv, envp);
	while (1)
	{
		input = NULL;
		setup_signals_interactive();
		input = readline("minishell$ ");
		setup_signals_noninteractive();
		if (!input)
		{
			clean_free_ctrld(shell);
			ft_printf("exit\n");
			exit(g_exit_status);
		}
		if (*input)
		{
			handle_input(input, shell);
			free(input);
		}
	}
	clean_free(shell);
	return (g_exit_status);
}

t_shell	*prepare_shell(int argc, char **argv, char **envp)
{
	t_shell	*shell;
	t_env	*env;

	(void)argc;
	(void)argv;
	shell = malloc(sizeof(t_shell));
	if (!shell)
		exit(EXIT_FAILURE);
	env = create_env_list(envp);
	shell->env = env;
	shell->ast = NULL;
	return (shell);
}

void	handle_input(char *input, t_shell *shell)
{
	t_tokens	*head;
	t_ast		*ast;

	add_history(input);
	head = new_token_node();
	tokenize(input, head, shell);
	type_tokens(head);
	if (check_syntax(head) == -1)
	{
		free_token_list(head);
		return ;
	}
	ast = build_ast(getlast_token(head), shell);
	shell->ast = ast;
	free_token_list(head);
	if (ast)
		exec(ast, shell, 0);
	if (shell && shell->ast)
		free_ast(ast);
}
