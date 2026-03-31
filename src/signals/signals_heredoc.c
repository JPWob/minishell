/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:47:39 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:47:41 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

void	setup_signals_heredoc_child(void)
{
	setup_signal_action(SIGINT, handle_sigint_heredoc_child, 0);
	setup_signal_action(SIGQUIT, SIG_IGN, 0);
}

void	setup_signals_heredoc(void)
{
	setup_signal_action(SIGINT, handle_sigint_heredoc, 0);
	setup_signal_action(SIGQUIT, SIG_IGN, 0);
}
