/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mem.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 13:34:52 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/02 12:07:35 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		*(char *)(dest + i) = *(char *)(src + i);
		i++;
	}
	return (dest);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (dest > src)
	{
		i = 1;
		while (i <= n)
		{
			*(char *)(dest + (n - i)) = *(char *)(src + (n - i));
			i++;
		}
	}
	else
	{
		i = 0;
		while (i < n)
		{
			*(char *)(dest + i) = *(char *)(src + i);
			i++;
		}
	}
	return (dest);
}

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (*(unsigned char *)(s + i) == (unsigned char)c)
			return ((void *)(s + i));
		i++;
	}
	return (NULL);
}

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (*(unsigned char *)(s1 + i) != *(unsigned char *)(s2 + i))
			return (*(unsigned char *)(s1 + i) - *(unsigned char *)(s2 + i));
		i++;
	}
	return (0);
}
/*
#include <stdio.h>
#include <string.h>
*/
//memmove
/*
int	main(void)
{
	const char	base[] = "Hello World";
	const char	*s1 = base;
	//char	*s2 = (char *)(base + 5);
	//printf("s1: %s\ns2: %s\n\n\n", s1, s2);
	printf("s2: %s\n", (char *)memmove(NULL, NULL, 0));
	printf("s1: %s\n", s1);
}*/
//memchr
/*
int	main(void)
{
	const char	*s = "Hello World";
	int	c = 'W';
	size_t	n = 7;
	
	char	*r1 = ft_memchr(s, c, n);
	char	*r2 = memchr(s, c, n);
	
	printf("Base: %s\nChar: %c\nn: %zu\n\n", s, c, n);
	printf("custom: %s\nactual: %s\n", r1, r2);
}*/
//memcmp
/*
int	main(void)
{
	const char	*s1 = "Hello World";
	const char	*s2 = "HelLo World";
	size_t	n = 5;
	
	printf("c: %i\na: %i\n", ft_memcmp(s1, s2, n), memcmp(s1, s2, n));
}*/
