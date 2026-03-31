/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/24 15:03:58 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/25 16:41:53 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	num_len(int *n, int *p_m);
static void		int_to_chr(int num, size_t len, char *dest);

char	*ft_itoa(int n)
{
	char	*dest;
	int		p_m;
	size_t	len;

	len = 0;
	p_m = 0;
	if (n == 0)
		return (ft_strdup("0"));
	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	len = num_len(&n, &p_m);
	if (p_m == 1)
		len++;
	dest = (char *)malloc(len + 1);
	if (dest == NULL)
		return (NULL);
	if (p_m == 1)
	{
		dest[0] = '-';
		int_to_chr(n, len - 1, &dest[1]);
	}
	else
		int_to_chr(n, len, dest);
	dest[len] = '\0';
	return (dest);
}

static size_t	num_len(int *n, int *p_m)
{
	size_t	len;
	int		num;

	num = *n;
	if (num < 0)
	{
		*p_m = 1;
		num = -num;
		*n = num;
	}
	len = 0;
	while (num > 0)
	{
		num /= 10;
		len++;
	}
	return (len);
}

static void	int_to_chr(int num, size_t len, char *dest)
{
	size_t	counter;

	counter = len - 1;
	while (num > 0)
	{
		dest[counter] = (num % 10) + '0';
		num /= 10;
		counter--;
	}
}
