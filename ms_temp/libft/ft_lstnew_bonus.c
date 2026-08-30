/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 11:22:54 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/22 23:28:56 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_env	*ft_lstnew(char *name, char *str)
{
	t_env	*new;

	new = (t_env *)malloc(sizeof(t_env));
	if (!new || !name)
		return (NULL);
	new->name = name;
	new->str = str;
	new->ignore = 0;
	new->next = NULL;
	return (new);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*str = "Hello";
	t_list	*lst = ft_lstnew((void *)str);
	
	printf("str: %s\nlst: %s\n", str, (char *)lst->content);
}*/
