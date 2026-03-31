/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:36:04 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/12 14:18:38 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static int	count_args(char **argv)
{
	int	count;

	count = 0;
	if (!argv)
		return (0);
	while (argv[count])
		count++;
	return (count);
}

static int	is_valid_number(char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	get_bi_exit_status(char *arg)
{
	long	exit_code;

	if (!arg)
		return (0);
	if (!is_valid_number(arg))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(arg, 2);
		ft_putendl_fd(": numeric argument required", 2);
		return (2);
	}
	exit_code = ft_atoi(arg);
	return (exit_code);
}

static void	cleanup_and_exit(t_shell *shell, int exit_status)
{
	ft_putendl_fd("exit", 1);
	clean_free(shell);
	exit(exit_status);
}

int	bi_exit(char **argv, t_shell *shell)
{
	int	exit_status;
	int	argc;

	if (!shell)
		return (1);
	argc = count_args(argv);
	if (argc > 2)
	{
		ft_putendl_fd("minishell: exit: too many arguments", 2);
		g_exit_status = 1;
		return (1);
	}
	exit_status = 0;
	if (argc > 0)
		exit_status = get_bi_exit_status(argv[1]);
	cleanup_and_exit(shell, exit_status);
	return (0);
}
