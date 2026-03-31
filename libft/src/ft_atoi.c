/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 21:26:22 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/20 21:07:46 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static const char	*check_empty(const char *str);
static const char	*plus_or_minus(const char *str, int *pm);

int	ft_atoi(const char *str)
{
	int	pm;
	int	result;
	int	i;

	pm = 1;
	result = 0;
	i = 0;
	str = check_empty(str);
	str = plus_or_minus(str, &pm);
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10;
		result = result + str[i] - 48;
		i++;
	}
	result = result * pm;
	return (result);
}

static const char	*check_empty(const char *str)
{
	int	i;

	i = 0;
	while ((str[i] >= '\t' && str[i] <= '\r') || str[i] == ' ')
		i++;
	return (&str[i]);
}

static const char	*plus_or_minus(const char *str, int *pm)
{
	if ((*str == '+' || *str == '-'))
	{
		if (*str == '-')
			*pm = *pm * -1;
		return (&(*(str + 1)));
	}
	return (str);
}
