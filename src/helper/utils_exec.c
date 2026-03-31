/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 12:12:52 by jpaselt           #+#    #+#             */
/*   Updated: 2025/09/12 15:07:50 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

pid_t	do_fork(void);
void	do_close(int *fd);
char	*join_key_value(const char *key, const char *value);
char	**list_to_array(t_env *env);
void	restore_std_fds(int saved_stdin, int saved_stdout);

pid_t	do_fork(void)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		exit(EXIT_FAILURE);
	return (pid);
}

void	do_close(int *fd)
{
	close(fd[0]);
	close(fd[1]);
}

char	*join_key_value(const char *key, const char *value)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(key, "=");
	if (!tmp)
		exit(EXIT_FAILURE);
	res = ft_strjoin(tmp, value);
	free(tmp);
	return (res);
}

char	**list_to_array(t_env *env)
{
	int		count;
	char	**arr;
	t_env	*tmp;
	int		i;

	count = 0;
	tmp = env;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	arr = malloc(sizeof(char *) * (count + 1));
	if (!arr)
		exit(EXIT_FAILURE);
	i = 0;
	while (env)
	{
		arr[i++] = join_key_value(env->key, env->value);
		env = env->next;
	}
	arr[i] = NULL;
	return (arr);
}

void	restore_std_fds(int saved_stdin, int saved_stdout)
{
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return ;
}
