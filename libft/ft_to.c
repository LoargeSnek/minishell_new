/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_to.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 13:31:56 by flaltens          #+#    #+#             */
/*   Updated: 2025/09/30 14:03:05 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}
/*
#include <stdio.h>

int	main(void)
{
	char	tu[] = "klANg 98Vie-NNA";
	char	tl[] = "klANg 98Vie-NNA";
	
	printf("Base: %s\ntolower: ", tu);
	int	i = 0;
	while (tl[i] != '\0')
	{
		printf("%c", ft_tolower((int)tl[i]));
		i++;
	}
	printf("\ntoupper: ");
	i = 0;
	while (tl[i] != '\0')
	{
		printf("%c", ft_toupper((int)tu[i]));
		i++;
	}
	printf("\n");
}*/
