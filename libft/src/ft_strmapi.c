/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 16:53:57 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/24 18:36:35 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char	*dest;
	size_t	len;
	size_t	counter;

	len = ft_strlen(s);
	if (len == 0)
	{
		return (ft_strdup(""));
	}
	dest = (char *)malloc(len + 1);
	if (dest == NULL)
	{
		return (NULL);
	}
	counter = 0;
	while (counter < len)
	{
		dest[counter] = f(counter, s[counter]);
		counter++;
	}
	dest[len] = '\0';
	return (dest);
}
