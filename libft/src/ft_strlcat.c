/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/02 16:41:40 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/21 15:25:49 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	i;
	size_t	x;
	size_t	z;

	x = 0;
	z = ft_strlen(dest);
	i = z + ft_strlen(src);
	if (size == 0 || size <= z)
		return (ft_strlen(src) + size);
	while (src[x] != '\0' && (x < size - z - 1))
	{
		dest[z + x] = src[x];
		x++;
	}
	dest[z + x] = '\0';
	return (i);
}
