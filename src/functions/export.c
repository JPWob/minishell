/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:36:21 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:36:24 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

static int	is_valid_identifier(char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i])
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static char	*extract_key(char *assignment)
{
	char	*equal_pos;
	int		key_len;

	equal_pos = ft_strchr(assignment, '=');
	if (!equal_pos)
		return (ft_strdup(assignment));
	key_len = equal_pos - assignment;
	return (ft_substr(assignment, 0, key_len));
}

static int	export_assignment(char *assignment, t_env **env_list)
{
	char	*key;
	char	*value;
	char	*equal_pos;

	key = extract_key(assignment);
	if (!key)
		return (1);
	if (!is_valid_identifier(key))
	{
		ft_putstr_fd("minishell: export: `", 2);
		ft_putstr_fd(assignment, 2);
		ft_putendl_fd("': not a valid identifier", 2);
		free(key);
		return (1);
	}
	equal_pos = ft_strchr(assignment, '=');
	if (equal_pos)
		value = ft_strdup(equal_pos + 1);
	else
		value = NULL;
	set_env_value(env_list, key, value);
	free(key);
	if (value)
		free(value);
	return (0);
}

int	bi_export(char **argv, t_env **env_list)
{
	int	i;
	int	return_status;

	if (!argv || !env_list)
		return (1);
	if (!argv[1])
		return (0);
	return_status = 0;
	i = 1;
	while (argv[i])
	{
		if (export_assignment(argv[i], env_list))
		{
			return_status = 1;
			break ;
		}
		i++;
	}
	return (return_status);
}
