/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fprintf_numbers.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 17:12:50 by maeglin           #+#    #+#             */
/*   Updated: 2025/04/17 18:49:29 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	pf_putnbr_uint_fd(int fd, unsigned int n)
{
	char	output;
	int		count;

	count = 0;
	if (n > 9)
	{
		count += pf_putnbr_uint_fd(fd, n / 10);
	}
	output = n % 10 + '0';
	write (fd, &output, 1);
	count++;
	return (count);
}

int	pf_putnbr_int_fd(int fd, int n)
{
	char	output;
	int		count;

	count = 0;
	if (n == -2147483648)
	{
		write (1, "-2147483648", 11);
		return (11);
	}
	if (n < 0)
	{
		write (1, "-", 1);
		count = count + 1;
		n = -n;
	}
	if (n > 9)
	{
		count += pf_putnbr_int_fd(fd, n / 10);
	}
	output = n % 10 + '0';
	write (fd, &output, 1);
	count++;
	return (count);
}

int	pf_putnbr_hex_fd(int fd, size_t n, char x)
{
	char	output;
	int		count;

	count = 0;
	if (n > 15)
		count += pf_putnbr_hex_fd(fd, n / 16, x);
	output = n % 16;
	if (output > 9)
	{
		if (x == 'x')
			output += 'a' - 10;
		else
			output += 'A' - 10;
	}
	else
		output += '0';
	write (fd, &output, 1);
	count++;
	return (count);
}

int	pf_print_address_fd(int fd, void *ptr)
{
	if (ptr == NULL)
	{
		write(fd, "(nil)", 5);
		return (5);
	}
	write(fd, "0x", 2);
	return (pf_putnbr_hex_fd(fd, (size_t)ptr, 'x') + 2);
}
