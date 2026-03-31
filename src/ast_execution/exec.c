/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:21:47 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/12 13:37:18 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	exec_cmd(t_ast *node, t_shell *shell, int in_child);
void	exec_pipe(t_ast *node, t_shell *shell);
void	exec(t_ast *ast, t_shell *shell, int in_child);
char	*get_path(char *cmd, t_shell *shell);

void	exec(t_ast *ast, t_shell *shell, int in_child)
{
	t_ast	*node;
	int		pid;
	int		saved_stdin;
	int		saved_stdout;

	node = ast;
	if (node->type == NODE_PIPE)
		exec_pipe(ast, shell);
	else if (node->type == NODE_CMD)
	{
		saved_stdin = dup(STDIN_FILENO);
		saved_stdout = dup(STDOUT_FILENO);
		if (is_bi_function(node->argv))
			exec_cmd(ast, shell, in_child);
		else if (in_child)
			exec_cmd(ast, shell, 1);
		else
		{
			pid = do_fork();
			if (pid == 0)
				exec_cmd(ast, shell, 1);
			wait_and_status(pid);
		}
		restore_std_fds(saved_stdin, saved_stdout);
	}
}

void	exec_pipe(t_ast *node, t_shell *shell)
{
	int		fd[2];
	pid_t	pid_l;
	pid_t	pid_r;

	pipe(fd);
	pid_l = do_fork();
	if (pid_l == 0)
	{
		dup2(fd[1], STDOUT_FILENO);
		do_close(fd);
		exec(node->left, shell, 1);
		exit(EXIT_SUCCESS);
	}
	pid_r = do_fork();
	if (pid_r == 0)
	{
		dup2(fd[0], STDIN_FILENO);
		do_close(fd);
		exec(node->right, shell, 1);
	}
	do_close(fd);
	wait_and_status(pid_l);
	wait_and_status(pid_r);
}

void	exec_cmd(t_ast *node, t_shell *shell, int in_child)
{
	char	*path;
	char	**env;

	if (redirect(node->redirections) == -1)
	{
		if (in_child)
			exit(g_exit_status);
		else
			return ;
	}
	if (is_bi_function(node->argv))
	{
		g_exit_status = execute_builtin(node->argv, shell);
		if (in_child)
			exit(g_exit_status);
		else
			return ;
	}
	if (!node->argv[0])
		exit(0);
	path = get_path(node->argv[0], shell);
	env = list_to_array(shell->env);
	setup_signals_default();
	execve(path, node->argv, env);
	error_execve(path, shell);
}

char	*get_path(char *cmd, t_shell *shell)
{
	int		i;
	char	*path_env;
	char	**paths;
	char	*tmp;
	char	*join;

	if (ft_strchr(cmd, '/'))
		return (cmd);
	path_env = get_env_value(shell->env, "PATH");
	if (!path_env)
		error_path(cmd, shell);
	paths = ft_split(path_env, ':');
	i = -1;
	while (paths[++i])
	{
		tmp = ft_strjoin(paths[i], "/");
		join = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(join, X_OK) == 0)
			break ;
		free(join);
	}
	if (!paths[i])
		error_cmd(cmd, shell, paths);
	return (join);
}
