/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 16:26:58 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 16:34:54 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char			*r;
	unsigned int	i;

	r = (char *)malloc((ft_strlen(s) + 1) * sizeof(char));
	if (!r)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		r[i] = (*f)(i, (char)s[i]);
		i++;
	}
	r[i] = '\0';
	return (r);
}
/*
#include <stdio.h>

char	helper(unsigned int i, char c)
{
	return (c + (char)i);
}

int	main(void)
{
	const char *s = "aaaaaa";
	
	char	*r = ft_strmapi(s, &helper);
	printf("base: %s\nres: %s\n", s, r);
}*/
