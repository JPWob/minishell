/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:11:02 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/12 13:45:09 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	error_execve(const char *path, t_shell *shell);
int		check_access(const char *filename);
void	error_cmd(char *cmd, t_shell *shell, char **path);
void	error_path(char *cmd, t_shell *shell);
int		error_syntax(void);

void	error_execve(const char *path, t_shell *shell)
{
	if (errno == ENOENT)
	{
		ft_fprintf(STDERR_FILENO, "minishell: %s: No such file or directory\n",
			path);
		g_exit_status = 127;
	}
	else
	{
		if (errno == EACCES)
			ft_fprintf(STDERR_FILENO, "minishell: %s: Permission denied\n",
				path);
		else if (errno == EISDIR)
			ft_fprintf(STDERR_FILENO, "minishell: %s: Is a directory\n", path);
		else if (errno == ENOEXEC)
			ft_fprintf(2, "minishell: %s: cannot execute binary file\n", path);
		else
			ft_fprintf(STDERR_FILENO, "minishell: %s: %s\n", path,
				strerror(errno));
		g_exit_status = 126;
	}
	clean_free(shell);
	exit(g_exit_status);
}

int	check_access(const char *filename)
{
	if (access(filename, R_OK) == -1)
	{
		ft_fprintf(STDERR_FILENO, "minishell: '%s': %s\n", filename,
			strerror(errno));
		if (errno == EACCES)
			g_exit_status = 126;
		else if (errno == ENOENT)
			g_exit_status = 1;
		else
			g_exit_status = 1;
		return (-1);
	}
	return (0);
}

void	error_cmd(char *cmd, t_shell *shell, char **paths)
{
	int	i;

	i = 0;
	ft_fprintf(STDERR_FILENO, "%s: command not found\n", cmd);
	g_exit_status = 127;
	clean_free(shell);
	while (paths[i])
	{
		free(paths[i]);
		i++;
	}
	free(paths);
	exit(g_exit_status);
}

void	error_path(char *cmd, t_shell *shell)
{
	ft_fprintf(STDERR_FILENO, "minishell: %s: No such file or directory\n",
		cmd);
	g_exit_status = 127;
	clean_free(shell);
	exit(g_exit_status);
}

int	error_syntax(void)
{
	ft_fprintf(STDERR_FILENO,
		"minishell: syntax error near unexpected token `newline'\n");
	g_exit_status = 2;
	return (-1);
}
