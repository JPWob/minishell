/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:35:55 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:35:57 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

int	bi_env(char **argv, t_env *env_list)
{
	t_env	*current;

	(void)argv;
	if (!env_list)
		return (1);
	current = env_list;
	while (current)
	{
		if (current->key && current->value)
		{
			ft_putstr_fd(current->key, 1);
			write(1, "=", 1);
			ft_putstr_fd(current->value, 1);
			write(1, "\n", 1);
		}
		current = current->next;
	}
	return (0);
}
