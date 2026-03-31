/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 13:58:52 by maeglin           #+#    #+#             */
/*   Updated: 2024/11/28 18:44:09 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*result_list;
	t_list	*save_result;
	void	*buffer;

	if (!lst || !f || !del)
		return (0);
	result_list = NULL;
	while (lst)
	{
		buffer = f(lst->content);
		save_result = ft_lstnew(buffer);
		if (!save_result)
		{
			del(buffer);
			ft_lstclear(&result_list, del);
			return (0);
		}
		ft_lstadd_back(&result_list, save_result);
		lst = lst->next;
	}
	save_result->next = NULL;
	return (result_list);
}
