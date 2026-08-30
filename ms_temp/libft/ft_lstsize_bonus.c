/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:23:04 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:23:09 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_env *lst)
{
	int		i;
	t_env	*temp;

	if (!lst)
		return (0);
	i = 1;
	temp = lst;
	while (temp->next != NULL)
	{
		temp = temp->next;
		i++;
	}
	return (i);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s = "H";
	t_list	*start = ft_lstnew((void *)s);
	t_list	*lst = start;
	
	int	i = 1;
	//should have 5 elements with this
	while (i < 5)
	{
		lst->next = ft_lstnew((void *)s);
		lst = lst->next;
		i++;
	}
	printf("should: %i\nhave: %i\n\n", i, ft_lstsize(start));
	while (start)
	{
		printf("%s\n", (char *)start->content);
		start = start->next;
	}
}*/
