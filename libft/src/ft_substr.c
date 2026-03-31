/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 19:37:33 by maeglin           #+#    #+#             */
/*   Updated: 2025/08/07 19:39:19 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dest;
	size_t	x;
	size_t	y;
	size_t	s_len;

	x = 0;
	y = start;
	s_len = ft_strlen(s);
	if (!s || start >= s_len)
		return (ft_calloc(1, 1));
	if (len > s_len - start)
		len = s_len - start;
	dest = (char *)malloc(len + 1);
	if (dest == NULL)
		return (NULL);
	while (x < len && y < s_len)
	{
		dest[x] = s[y];
		x++;
		y++;
	}
	dest[x] = '\0';
	return (dest);
}
