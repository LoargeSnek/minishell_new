/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:22:34 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:22:38 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_env	*ft_lstlast(t_env *lst)
{
	t_env	*temp;

	if (!lst)
		return (NULL);
	temp = lst;
	while (temp->next != NULL)
		temp = temp->next;
	return (temp);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello ";
	char	*s2 = "World";
	char	*s3 = "!";
	t_list	*start = ft_lstnew((void *)s1);
	t_list	*lst = start;
	lst->next = ft_lstnew((void *)s2);
	lst->next->next = ft_lstnew((void *)s3);
	
	t_list	*temp = ft_lstlast(start);
	printf("last node content: %s\n", (char *)temp->content);
}*/
