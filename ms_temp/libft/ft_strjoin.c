/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 17:33:12 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/22 23:56:14 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*r;
	size_t	l;
	size_t	i;

	if (!s1 || !s2)
		return (NULL);
	l = ft_strlen(s1) + ft_strlen(s2) + 1;
	r = (char *)malloc(l * sizeof(char));
	if (!r)
		return (NULL);
	l = 0;
	i = 0;
	while (s1[i] != '\0')
	{
		r[i] = s1[i];
		i++;
	}
	while (s2[l] != '\0')
		r[i++] = s2[l++];
	r[i] = '\0';
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s1 = "Hello W";
	char	*s2 = "orld!";
	char	*r = ft_strjoin(s1, s2);
	printf("s1: %s\ns2: %s\nresult: %s\n", s1, s2, r);
	free(r);
}*/
