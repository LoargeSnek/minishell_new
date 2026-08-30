/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 13:33:02 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/10 13:43:33 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	get_digits(unsigned int n)
{
	int	l;

	l = 1;
	while (n >= 16)
	{
		n /= 16;
		l++;
	}
	return (l);
}

static void	do_calc(unsigned int n, int c)
{
	if (n >= 16)
	{
		do_calc(n / 16, c);
		n %= 16;
	}
	if (n >= 10)
		ft_write_char(n + 55 + c);
	else
		ft_write_char(n + 48);
}

int	ft_print_hex(unsigned int n, int c)
{
	int	l;

	l = get_digits(n);
	do_calc(n, c);
	return (l);
}
