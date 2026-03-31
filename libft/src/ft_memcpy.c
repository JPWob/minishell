/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 14:08:23 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/18 18:10:44 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*scr_ptr;
	unsigned char	*dest_ptr;

	i = 0;
	if (src == 0 && dest == 0)
	{
		return (NULL);
	}
	scr_ptr = (unsigned char *)src;
	dest_ptr = (unsigned char *)dest;
	while (i < n)
	{
		dest_ptr[i] = scr_ptr[i];
		i++;
	}
	return (dest);
}
