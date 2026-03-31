/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/30 18:58:47 by maeglin           #+#    #+#             */
/*   Updated: 2025/02/20 17:00:06 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	arg_handling(char *input, va_list args);

int	ft_printf(const char *input, ...)
{
	int		counter;
	va_list	args;

	counter = 0;
	va_start(args, input);
	while (*input)
	{
		if (*input == '%')
		{
			counter += arg_handling((char *)input, args);
			input++;
		}
		else
		{
			counter += pf_putchar(*input);
		}
		input++;
	}
	va_end(args);
	return (counter);
}

static int	arg_handling(char *input, va_list args)
{
	int	i;

	i = 0;
	input++;
	if (*input == 'c')
		i += pf_putchar((va_arg(args, int)));
	else if (*input == 's')
		i += pf_putstr(va_arg(args, char *));
	else if (*input == 'p')
		i += pf_print_address(va_arg(args, char *));
	else if (*input == 'd' || *input == 'i')
		i += pf_putnbr_int(va_arg(args, int));
	else if (*input == 'u')
		i += pf_putnbr_uint(va_arg(args, unsigned int));
	else if (*input == 'x' || *input == 'X')
		i += pf_putnbr_hex(va_arg(args, unsigned int), *input);
	else if (*input == '%')
		i += pf_putchar('%');
	return (i);
}
