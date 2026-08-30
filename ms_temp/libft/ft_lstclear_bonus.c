/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:21:54 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:21:58 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_env **lst, void (*del)(char *))
{
	t_env	*temp;
	t_env	*temp2;

	temp = *lst;
	while (temp != NULL)
	{
		del(temp->name);
		del(temp->str);
		temp2 = temp;
		temp = temp->next;
		free(temp2);
	}
	*lst = NULL;
}
/*
void	delete(void *content)
{
	//free(content);
}

int	main(void)
{
	char	*s1 = "Hello";
	char	*s2 = "Wor";
	t_list	*start = ft_lstnew((void *)s1);
	start->next = ft_lstnew((void *)s2);
	ft_lstclear(&start, &delete);
}*/
