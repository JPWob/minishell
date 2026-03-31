/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/30 18:58:47 by maeglin           #+#    #+#             */
/*   Updated: 2025/04/17 18:51:18 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	arg_handling(int fd, char *input, va_list args);

int	ft_fprintf(int fd, const char *input, ...)
{
	int		counter;
	va_list	args;

	counter = 0;
	va_start(args, input);
	while (*input)
	{
		if (*input == '%')
		{
			counter += arg_handling(fd, (char *)input, args);
			input++;
		}
		else
		{
			counter += pf_putchar_fd(fd, *input);
		}
		input++;
	}
	va_end(args);
	return (counter);
}

static int	arg_handling(int fd, char *input, va_list args)
{
	int	i;

	i = 0;
	input++;
	if (*input == 'c')
		i += pf_putchar_fd(fd, (va_arg(args, int)));
	else if (*input == 's')
		i += pf_putstr_fd(fd, va_arg(args, char *));
	else if (*input == 'p')
		i += pf_print_address_fd(fd, va_arg(args, char *));
	else if (*input == 'd' || *input == 'i')
		i += pf_putnbr_int_fd(fd, va_arg(args, int));
	else if (*input == 'u')
		i += pf_putnbr_uint_fd(fd, va_arg(args, unsigned int));
	else if (*input == 'x' || *input == 'X')
		i += pf_putnbr_hex_fd(fd, va_arg(args, unsigned int), *input);
	else if (*input == '%')
		i += pf_putchar_fd(fd, '%');
	return (i);
}
