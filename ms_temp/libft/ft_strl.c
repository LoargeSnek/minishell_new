/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strl.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:33:56 by flaltens          #+#    #+#             */
/*   Updated: 2025/09/30 13:21:48 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
	{
		i = ft_strlen((char *)src);
		return (i);
	}
	i = 0;
	while (src[i] != '\0' && i < size - 1)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	while (src[i] != '\0')
		i++;
	return (i);
}

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	dl;
	size_t	sl;
	size_t	i;

	dl = ft_strlen(dest);
	sl = ft_strlen((char *)src);
	i = 0;
	if (size == 0 || dl >= size - 1)
	{
		if (dl >= size)
			return (size + sl);
		return (dl + sl);
	}
	sl += ft_strlen(dest);
	while (src[i] != '\0' && dl < size - 1)
	{
		dest[dl++] = src[i++];
	}
	dest[dl] = '\0';
	return (sl);
}
/*
#include <stdio.h>
#include <bsd/string.h>

int	main(void)
{
	char	s1[] = "Hello ";
	char	s2[] = "World";
	int	i = strlcpy(s1, s2, 3);
	printf("%s\n%i", s1, i);
}*/
