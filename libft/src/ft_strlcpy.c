/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/02 16:41:40 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/21 15:25:07 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;
	size_t	x;

	x = 0;
	i = ft_strlen((char *)src);
	if (size == 0)
		return (i);
	while (src[x] && (x + 1) < size)
	{
		dest[x] = src[x];
		x++;
	}
	dest[x] = '\0';
	return (i);
}
