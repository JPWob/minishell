/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 16:52:02 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/28 18:47:28 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*buffer;
	t_list	*buffer2;

	if (lst == NULL || *lst == NULL || del == NULL)
	{
		return ;
	}
	buffer = *lst;
	while (buffer != NULL)
	{
		buffer2 = buffer;
		del(buffer2->content);
		buffer = buffer->next;
		free(buffer2);
	}
	*lst = NULL;
}
