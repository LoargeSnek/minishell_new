/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:22:06 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:22:12 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	ft_lstdelone(t_env *lst, void (*del)(char *))
{
	del(lst->name);
	del(lst->str);
	free(lst);
}
/*
#include <stdio.h>

void	delete(void *content)
{
	//free(content);
}

int	main(void)
{
	char	*s1 = "Hello";
	char	*s2 = "World";
	t_list	*start = ft_lstnew((void *)s1);
	t_list	*end = ft_lstnew((void *)s2);
	start->next = end;
	
	printf("%s | %s\n\n", (char *)start->content, (char *)start->next->content);
	ft_lstdelone(end, &delete);
	start->next = NULL;
	printf("After:\n");
	t_list	*temp = start;
	while (temp)
	{
		printf("%s\n", (char *)temp->content);
		if (!temp->next)
			break ;
		temp = temp->next;
	}
}*/
