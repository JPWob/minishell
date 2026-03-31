/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:47:13 by maeglin           #+#    #+#             */
/*   Updated: 2026/03/31 21:38:28 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static void	error_ctrl_d(char *limiter)
{
	write(2, "warning: here-document delimited by end-of-file (wanted `", 57);
	write(2, limiter, ft_strlen(limiter));
	write(2, "')\n", 3);
}

static void	write_in_heredoc(char *limiter, int tmp_file_fd, t_shell *shell)
{
	char		*limiter_with_n;
	char		*line;
	t_tokens	*token;

	limiter_with_n = ft_strjoin(limiter, "\n");
	ft_printf("> ");
	line = get_next_line(STDIN_FILENO);
	while (line && ft_strcmp(line, limiter_with_n))
	{
		token = new_token_node();
		tokenize(line, token, shell);
		expand_token(token, shell);
		ft_putstr_fd(token->token, tmp_file_fd);
		free(line);
		free_token_list(token);
		ft_printf("> ");
		line = get_next_line(STDIN_FILENO);
	}
	if (!line)
		error_ctrl_d(limiter);
	free(limiter_with_n);
	if (line)
		free(line);
}

int	heredoc(char *limiter, t_shell *shell, t_tokens *to_list)
{
	char	tmp_file_fd;
	int		pid;

	setup_signals_heredoc();
	tmp_file_fd = 0;
	pid = do_fork();
	if (pid == 0)
	{
		rl_clear_history();
		setup_signals_heredoc_child();
		tmp_file_fd = open(limiter, O_WRONLY | O_CREAT | O_TRUNC,
				0644);
		write_in_heredoc(limiter, tmp_file_fd, shell);
		clean_free(shell);
		free_token_list(to_list);
		close(tmp_file_fd);
		exit(0);
	}
	wait_and_status(pid);
	return (tmp_file_fd);
}
