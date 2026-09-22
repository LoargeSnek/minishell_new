/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:21:30 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/22 23:31:05 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_env **lst, t_env *enew)
{
	t_env	*temp;

	if (!enew)
		return ;
	if (!*lst)
		*lst = enew;
	else
	{
		temp = ft_lstlast(*lst);
		temp->next = enew;
	}
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello ";
	char	*s2 = "World";
	char	*s3 = "!";
	
	t_list	*start = ft_lstnew((void *)s1);
	t_list	**lst = &start;
	ft_lstadd_back(lst, ft_lstnew((void *)s2));
	ft_lstadd_back(lst, ft_lstnew((void *)s3));
	while (start)
	{
		printf("%s\n", (char *)start->content);
		start = start->next;
	}
}*/
