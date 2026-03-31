/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fprintf_chars.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 18:29:10 by maeglin           #+#    #+#             */
/*   Updated: 2025/04/17 18:49:43 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	pf_putchar_fd(int fd, char c)
{
	write(fd, &c, 1);
	return (1);
}

int	pf_putstr_fd(int fd, char *str)
{
	int	count;

	count = 0;
	if (!str)
	{
		write(fd, "(null)", 6);
		return (6);
	}
	while (str[count])
	{
		write(fd, &str[count], 1);
		count++;
	}
	return (count);
}
