/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 16:14:14 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/22 23:54:00 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*r;
	int		i;

	r = (char *)malloc((ft_strlen(s) + 1) * sizeof(char));
	if (!r || !s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		r[i] = s[i];
		i++;
	}
	r[i] = '\0';
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	char	*s = "Hello World";
	char	*r = ft_strdup(s);
	
	printf("Source: %s\nDest: %s\n", s, r);
	free(r);
}*/
