/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:22:21 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/06 11:22:24 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstiter(t_env *lst, void (*f)(char *))
{
	while (lst != NULL)
	{
		f(lst->str);
		lst = lst->next;
	}
}
/*
#include <stdio.h>

void	print_content(void *content)
{
	printf("%s\n", (char *)content);
}

int	main(void)
{
	char	*s1 = "Hello";
	char	*s2 = "World";
	char	*s3 = "!";
	t_list	*start = ft_lstnew((void*)s1);
	ft_lstadd_back(&start, ft_lstnew((void *)s2));
	ft_lstadd_back(&start, ft_lstnew((void *)s3));
	ft_lstiter(start, &print_content);
}*/
