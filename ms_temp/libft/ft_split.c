/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 14:13:03 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/02 12:04:42 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	r;
	size_t	i;

	r = 0;
	i = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c && s[i] != '\0')
			i++;
		if (s[i] != '\0')
			r++;
		while (s[i] != '\0' && s[i] != c)
			i++;
	}
	return (r);
}

static void	*free_all(char **s, size_t i)
{
	size_t	c;

	c = 0;
	while (c <= i)
	{
		free(s[c]);
		c++;
	}
	free(s);
	return (NULL);
}

static size_t	get_length(char const *s, size_t i, char c)
{
	size_t	l;

	l = 1;
	while (s[i + l] != '\0' && s[i + l] != c)
		l++;
	return (l);
}

static void	*outsourced_split(char **r, char const *s, char c)
{
	size_t	i;
	size_t	wc;
	size_t	l;

	i = 0;
	wc = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c && s[i] != '\0')
			i++;
		if (s[i] != '\0')
		{
			l = get_length(s, i, c);
			r[wc] = ft_substr(s, i, l);
			if (!r[wc])
				return (free_all(r, wc));
			wc++;
		}
		while (s[i] != c && s[i] != '\0')
			i++;
	}
	r[wc] = NULL;
	return (r);
}

char	**ft_split(char const *s, char c)
{
	char	**r;

	if (!s)
		return (NULL);
	r = (char **)malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!r)
		return (NULL);
	if (!outsourced_split(r, s, c))
		return (NULL);
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	char const	*str = "  Hello This is a Test. ";
	char	c = ' ';
	char	**res = ft_split(NULL, c);
	if (!res)
		return (0);
	
	printf("Base: %s\nSep: %c\n\nResult:\n", str, c);
	size_t	i = 0;
	while (res[i] != NULL)
	{
		printf("%s\n", res[i]);
		i++;
	}
	printf("%s\n", res[i]);
	free_all(res, i);
}*/
