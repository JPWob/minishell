/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:47:50 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/12 16:16:33 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

int	setup_signal_action(int signum, void (*handler)(int), int flags)
{
	struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = flags;
	if (sigaction(signum, &sa, NULL) == -1)
	{
		perror("sigaction");
		return (1);
	}
	return (0);
}

void	setup_signals_default(void)
{
	setup_signal_action(SIGINT, handle_sigint_default, 0);
	setup_signal_action(SIGQUIT, SIG_DFL, 0);
}

void	setup_signals_noninteractive(void)
{
	setup_signal_action(SIGINT, SIG_IGN, SA_RESTART);
	setup_signal_action(SIGQUIT, handle_sigquit_noninteractive, SA_RESTART);
}

void	setup_signals_interactive(void)
{
	setup_signal_action(SIGINT, handle_sigint_interactive, SA_RESTART);
	setup_signal_action(SIGQUIT, SIG_IGN, 0);
}
