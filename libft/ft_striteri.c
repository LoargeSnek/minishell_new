/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 16:36:13 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 16:40:32 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	unsigned int	i;

	i = 0;
	while (s[i] != '\0')
	{
		(*f)(i, &s[i]);
		i++;
	}
}
/*
#include <stdio.h>

void	helper(unsigned int i, char *c)
{
	*c += (char)i;
}

int	main(void)
{
	char s[] = "aaaaaa";
	
	printf("before: %s\n", s);
	ft_striteri(s, &helper);
	printf("res: %s\n", s);
}*/
