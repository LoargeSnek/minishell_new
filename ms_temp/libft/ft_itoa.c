/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 15:22:47 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 16:26:30 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_digits(int n)
{
	int	d;

	d = 1;
	if (n < 0)
		d++;
	while (n <= -10 || n >= 10)
	{
		n /= 10;
		d++;
	}
	return (d);
}

static int	do_neg(char *r, int n, int i)
{
	if (n <= -10)
	{
		i = do_neg(r, n / 10, i);
		do_neg(r, n % 10, i);
	}
	else
		r[i] = (n * -1) + '0';
	i++;
	return (i);
}

static int	do_pos(char *r, int n, int i)
{
	if (n >= 10)
	{
		i = do_pos(r, n / 10, i);
		do_pos(r, n % 10, i);
	}
	else
		r[i] = n + '0';
	i++;
	return (i);
}

char	*ft_itoa(int n)
{
	char	*r;
	int		i;
	int		d;

	d = count_digits(n);
	r = (char *)malloc((d + 1) * sizeof(char));
	if (!r)
		return (NULL);
	i = 0;
	if (n < 0)
	{
		r[0] = '-';
		do_neg(r, n, 1);
	}
	else
		do_pos(r, n, 0);
	r[d] = '\0';
	return (r);
}
/*
#include <stdio.h>

int	main(void)
{
	int	a = -2147483648;
	char	*r = ft_itoa(a);
	
	printf("Number: %i\nResult: %s\n", a, r);
	free(r);
}*/
