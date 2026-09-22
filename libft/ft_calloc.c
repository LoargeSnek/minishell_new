/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:48:31 by flaltens          #+#    #+#             */
/*   Updated: 2025/09/30 16:10:30 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	int		i;
	void	*r;

	if (nmemb == 0 || size == 0)
	{
		r = malloc(0);
		return (r);
	}
	i = (int)nmemb * (int)size;
	if (i / size != nmemb)
		return (NULL);
	r = (void *)malloc(i);
	if (!r)
		return (NULL);
	ft_bzero(r, i);
	return (r);
}
/*
int	main(void)
{
	int	*a = (int *)ft_calloc(0, sizeof(int));
	free(a);
}*/
