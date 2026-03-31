/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/22 18:55:41 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/24 18:21:17 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t		count_word(char const *s, char c);
static size_t		wordlen(const char *s, char c);
static void			free_all(char **arr, size_t count);

char	**ft_split(char const *s, char c)
{
	size_t		words_count;
	size_t		arr_cnt;
	size_t		len_word;
	char		**arr;

	words_count = count_word(s, c);
	arr = (char **)malloc((words_count + 1) * sizeof(char *));
	if (arr == NULL)
		return (NULL);
	arr[words_count] = NULL;
	arr_cnt = 0;
	while (arr_cnt < words_count)
	{
		while (*s == c)
			s++;
		len_word = wordlen(s, c);
		arr[arr_cnt] = (char *)malloc((len_word + 1) * sizeof(char));
		if (arr[arr_cnt] == NULL)
			return (free_all(arr, arr_cnt), NULL);
		ft_strlcpy(arr[arr_cnt], s, len_word + 1);
		s = s + len_word;
		arr_cnt++;
	}
	return (arr);
}

static size_t	count_word(char const *s, char c)
{
	size_t	counter;
	int		trigger;

	counter = 0;
	trigger = 0;
	while (*s)
	{
		if (*s != c && trigger == 0)
		{
			trigger = 1;
			counter++;
		}
		else if (*s == c)
		{
			trigger = 0;
		}
		s++;
	}
	return (counter);
}

static size_t	wordlen(const char *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != c)
	{
		len++;
	}
	return (len);
}

static void	free_all(char **arr, size_t count)
{
	while (count > 0)
	{
		free(arr[count - 1]);
		count--;
	}
	free(arr);
}
