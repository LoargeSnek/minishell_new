/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:21:41 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:21:45 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_env **lst, t_env *enew)
{
	enew->next = *lst;
	*lst = enew;
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello ";
	char	*s2 = "World";
	t_list	*tmp;
	t_list	*lst = ft_lstnew((void *)s2);
	t_list	*new = ft_lstnew((void *)s1);
	
	t_list	**big = &lst;
	ft_lstadd_front(big, new);
	tmp = big[0];
	while (tmp)
	{
		printf("%s", (char *)tmp->content);
		tmp = tmp->next;
	}
	printf("\n");
}*/
