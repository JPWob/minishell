/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:21:53 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/11 13:49:30 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/header.h"

int	redirect(t_red *red_head);
int	handle_infile(t_red *red);
int	handle_outfile(t_red *red);

int	redirect(t_red *red_head)
{
	t_red	*red;

	red = red_head;
	while (red)
	{
		if (red->type == NODE_HEREDOC || red->type == NODE_REDIR_IN)
			if (handle_infile(red) == -1)
				return (-1);
		if (red->type == NODE_REDIR_OUT || red->type == NODE_REDIR_APPEND)
			if (handle_outfile(red) == -1)
				return (-1);
		red = red->next;
	}
	return (0);
}

int	handle_infile(t_red *red)
{
	int	fd;

	fd = -1;
	if ((check_access(red->filename)) == -1)
		return (-1);
	fd = open(red->filename, O_RDONLY);
	if (fd < 0)
	{
		g_exit_status = 1;
		ft_fprintf(STDERR_FILENO, "bash: %s: No such file or directory",
			red->filename);
		return (-1);
	}
	dup2(fd, STDIN_FILENO);
	close(fd);
	return (0);
}

int	handle_outfile(t_red *red)
{
	int	fd;

	fd = -1;
	if (red->type == NODE_REDIR_OUT)
		fd = open(red->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (red->type == NODE_REDIR_APPEND)
		fd = open(red->filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
	{
		ft_fprintf(STDERR_FILENO, "minishell: %s: %s\n", red->filename,
			strerror(errno));
		g_exit_status = 1;
		return (-1);
	}
	dup2(fd, STDOUT_FILENO);
	close(fd);
	return (0);
}
