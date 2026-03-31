/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:35:47 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:35:50 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static int	has_newline_flag(char **args)
{
	if (args[1] && ft_strcmp(args[1], "-n") == 0)
		return (0);
	return (1);
}

static void	print_args(char **args, int start)
{
	int	i;

	i = start;
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
}

int	bi_echo(char **args, t_env *env_list)
{
	int	newline;
	int	start_index;

	(void)env_list;
	if (!args)
		return (0);
	newline = has_newline_flag(args);
	start_index = 1;
	if (!newline)
		start_index = 2;
	print_args(args, start_index);
	if (newline)
		ft_putchar_fd('\n', 1);
	return (0);
}
