/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:35:39 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:35:42 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static char	*get_target_directory(char *arg, t_env *env_list)
{
	char	*target;

	if (!arg || ft_strlen(arg) == 0)
	{
		target = get_env_value(env_list, "HOME");
		if (!target)
		{
			ft_putendl_fd("minishell: cd: HOME not set", 2);
			return (NULL);
		}
	}
	else if (ft_strcmp(arg, "-") == 0)
	{
		target = get_env_value(env_list, "OLDPWD");
		if (!target)
		{
			ft_putendl_fd("minishell: cd: OLDPWD not set", 2);
			return (NULL);
		}
		ft_putendl_fd(target, 1);
	}
	else
		target = arg;
	return (target);
}

static int	update_pwd_vars(t_env **env_list, char *old_pwd)
{
	char	*new_pwd;

	new_pwd = getcwd(NULL, 0);
	if (!new_pwd)
	{
		perror("minishell: cd: getcwd");
		return (1);
	}
	set_env_value(env_list, "OLDPWD", old_pwd);
	set_env_value(env_list, "PWD", new_pwd);
	free(new_pwd);
	free(old_pwd);
	return (0);
}

int	bi_cd(char **argv, t_env **env_list)
{
	char	*target_dir;
	char	*old_pwd;

	if (!argv || !env_list)
		return (1);
	if (argv[1] && argv[2])
	{
		ft_fprintf(STDERR_FILENO, "minishell: cd: too many arguments\n");
		return (1);
	}
	old_pwd = getcwd(NULL, 0);
	if (!old_pwd)
		return (perror("minishell: cd: getcwd"), 1);
	target_dir = get_target_directory(argv[1], *env_list);
	if (!target_dir)
		return (free(old_pwd), 1);
	if (chdir(target_dir) != 0)
	{
		ft_fprintf(STDERR_FILENO, "minishell: cd: %s: %s\n", target_dir,
			strerror(errno));
		free(old_pwd);
		return (1);
	}
	return (update_pwd_vars(env_list, old_pwd));
}
