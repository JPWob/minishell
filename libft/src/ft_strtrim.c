/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 13:39:57 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 13:55:17 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	contains_char(const char *array, const char c);

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*dest;
	size_t	start;
	size_t	end;

	if (!s1 || !set)
		return ((char *)s1);
	start = 0;
	while (s1[start] != '\0' && contains_char(set, s1[start]))
	{
		start++;
	}
	end = ft_strlen(s1);
	while (end > start && contains_char(set, s1[end - 1]))
	{
		end--;
	}
	dest = (char *)malloc(end - start + 1);
	if (dest == NULL)
	{
		return (NULL);
	}
	ft_strlcpy(dest, &s1[start], end - start + 1);
	return (dest);
}

static int	contains_char(const char *array, const char c)
{
	size_t	i;

	i = 0;
	while (array[i])
	{
		if (array[i] == c)
		{
			return (1);
		}
		i++;
	}
	return (0);
}
