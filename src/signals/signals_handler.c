/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_handler.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:47:23 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/12 15:02:23 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	handle_sigint_interactive(int signum)
{
	(void)signum;
	g_exit_status = 130;
	ft_putchar_fd('\n', 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	handle_sigint_heredoc_child(int signum)
{
	(void)signum;
	g_exit_status = 130;
	exit(g_exit_status);
}

void	handle_sigint_heredoc(int signum)
{
	(void)signum;
	g_exit_status = 130;
	ft_putchar_fd('\n', 1);
}

void	handle_sigquit_noninteractive(int signum)
{
	(void)signum;
	g_exit_status = 131;
	ft_putendl_fd("minishell: quit (core dumped) ", 2);
	ft_putchar_fd('\n', 1);
	rl_on_new_line();
}

void	handle_sigint_default(int signum)
{
	(void)signum;
	g_exit_status = 130;
	ft_putchar_fd('\n', 1);
	ft_fprintf(STDERR_FILENO, "signint_default\n");
	exit(0);
}
