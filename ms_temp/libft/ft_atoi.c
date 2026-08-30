/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 14:55:04 by flaltens          #+#    #+#             */
/*   Updated: 2025/09/30 15:13:16 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	do_neg(const char *n)
{
	int	r;
	int	i;

	i = 0;
	r = 0;
	r -= n[i] - 48;
	i++;
	while (n[i] >= '0' && n[i] <= '9')
	{
		r *= 10;
		r -= n[i] - 48;
		i++;
	}
	return (r);
}

static int	do_pos(const char *n)
{
	int	r;
	int	i;

	i = 0;
	r = n[i] - 48;
	i++;
	while (n[i] >= '0' && n[i] <= '9')
	{
		r *= 10;
		r += n[i] - 48;
		i++;
	}
	return (r);
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	r;
	int	n;

	i = 0;
	n = 0;
	r = 0;
	while (nptr[i] == ' ' || nptr[i] == '\f' || nptr[i] == '\n'
		|| nptr[i] == '\r' || nptr[i] == '\t' || nptr[i] == '\v')
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			n = 1;
		i++;
	}
	if (nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (n == 1)
			r = do_neg(&nptr[i]);
		else
			r = do_pos(&nptr[i]);
	}
	return (r);
}
/*
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	char	*a = " 	 +-2147483648fdsf)";

	printf("string: %s\natoi: %i\nft_atoi: %i", a, atoi(a), ft_atoi(a));
}*/
