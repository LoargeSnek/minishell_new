/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strn.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:19:10 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 17:07:13 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (s1[i] != '\0' && i < n)
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		i++;
	}
	if (s1[i] != s2[i] && i < n)
		return (s1[i] - s2[i]);
	return (0);
}

static int	check_big(const char *b, const char *l, size_t i, size_t len)
{
	size_t	y;

	y = 0;
	while (i <= len && l[y] != '\0' && b[i] != '\0')
	{
		if (l[y] != b[i])
			break ;
		i++;
		y++;
	}
	if (l[y] == '\0' && i <= len)
		return (1);
	return (0);
}

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;

	i = 0;
	if (!*little)
		return ((char *)big);
	while (big[i] != '\0' && i <= len)
	{
		if (big[i] == little[0])
			if (check_big(big, little, i, len) == 1)
				return ((char *)(big + i));
		i++;
	}
	return (NULL);
}
/*
#include <stdio.h>
#include <bsd/string.h>
*/
//strncmp
/*
int	main(void)
{
	const char	*s1 = "HelAo World";
	const char	*s2 = "HelCo World";
	size_t	n = 5;
	
	printf("c: %i\na: %i\n", ft_strncmp(s1, s2, n), strncmp(s1, s2, n));
}*/
//strnstr
/*
int	main(void)
{
	const char	*s1 = "Hello 42VieVienna World!";
	const char	*s2 = "Vienna";
	size_t	l = 17;
	
	char	*r2 = strnstr(s1, s2, l);
	
	printf("c: %s\na: %s\n", ft_strnstr(s1, s2, l), r2);
}*/
