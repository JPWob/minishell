/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 13:00:43 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/28 18:56:00 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	x;
	size_t	y;

	x = 0;
	y = ft_strlen(little);
	if (y == 0)
	{
		return ((char *)big);
	}
	while (big[x] && x < len)
	{
		if (x + y > len)
		{
			return (0);
		}
		if (!ft_strncmp(big + x, little, y))
			return ((char *)&big[x]);
		x++;
	}
	return (0);
}
