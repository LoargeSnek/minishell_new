/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 16:45:47 by flaltens          #+#    #+#             */
/*   Updated: 2025/09/30 17:21:16 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	char	*r;

	if (ft_strlen(s) <= start)
	{
		r = ft_strdup("");
		return (r);
	}
	i = 0;
	while (s[start + i] != '\0' && i < len)
		i++;
	r = (char *)malloc(i + 1);
	if (!r)
		return (NULL);
	i = 0;
	while (s[start + i] != '\0' && i < len)
	{
		r[i] = s[start + i];
		i++;
	}
	r[i] = '\0';
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	char const	*str = "Hello World";
	char	*sub = ft_substr(str, 2, 5);
	
	printf("Base: %s\nSub: %s\n", str, sub);
	free(sub);
}*/
