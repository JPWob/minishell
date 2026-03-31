/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:37:43 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:37:45 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static void	print_pwd_error(void)
{
	ft_putendl_fd("minishell: pwd: cannot get current directory", 2);
}

static char	*get_current_directory(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		print_pwd_error();
		return (0);
	}
	return (cwd);
}

int	bi_pwd(char **argv, t_env *env_list)
{
	char	*current_dir;

	(void)argv;
	(void)env_list;
	current_dir = get_current_directory();
	if (!current_dir)
		return (1);
	ft_putendl_fd(current_dir, 1);
	free(current_dir);
	return (0);
}
