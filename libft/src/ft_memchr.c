/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 14:08:23 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/22 22:11:04 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*scr_ptr;

	i = 0;
	scr_ptr = (unsigned char *)s;
	while (i < n)
	{
		if ((unsigned char)c == scr_ptr[i])
		{
			return ((void *) &scr_ptr[i]);
		}
		i++;
	}
	return (NULL);
}
