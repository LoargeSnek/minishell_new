/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 13:30:19 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 17:30:52 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	get_length(char const *s1, char const *set)
{
	int	i;
	int	a;
	int	l;

	l = ft_strlen(s1);
	i = 0;
	while (l - 1 >= 0)
	{
		a = 0;
		while (set[a] != '\0' && s1[l - 1] != set[a])
			a++;
		if (set[a] == '\0')
			break ;
		l--;
	}
	while (s1[i] != '\0')
	{
		a = 0;
		while (set[a] != '\0' && s1[i] != set[a])
			a++;
		if (set[a] == '\0')
			break ;
		i++;
	}
	return (l - i);
}

static int	check_set(char const c, char const *set)
{
	size_t	i;

	i = 0;
	while (set[i] != '\0')
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		l;
	int		i;
	int		s;
	char	*r;

	l = get_length(s1, set) + 1;
	if (l <= 0)
	{
		r = ft_strdup("");
		if (!r)
			return (NULL);
		return (r);
	}
	r = (char *)malloc(l * sizeof(char));
	if (!r)
		return (NULL);
	s = 0;
	while (s1[s] != '\0' && check_set(s1[s], set) == 1)
		s++;
	i = 0;
	while (s1[s] != '\0' && i < l - 1)
		r[i++] = s1[s++];
	r[i] = '\0';
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	const char	*s1 = "Hello World!";
	const char	*set = "Hello World!";
	
	char	*r = ft_strtrim(s1, set);
	printf("Base: %s\nSet: %s\nResult: %s", s1, set, r);
	free(r);
}*/
