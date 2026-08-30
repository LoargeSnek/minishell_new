/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 17:30:42 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/07 17:33:29 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	get_digits(int i)
{
	int	d;

	d = 1;
	if (i < 0)
		d++;
	while (i <= -10 || i >= 10)
	{
		d++;
		i /= 10;
	}
	return (d);
}

static void	do_neg(int i)
{
	if (i <= -10)
	{
		do_neg(i / 10);
		i = i % 10;
	}
	i *= -1;
	ft_write_char(i + 48);
}

static void	do_pos(int i)
{
	if (i >= 10)
	{
		do_pos(i / 10);
		i = i % 10;
	}
	ft_write_char(i + 48);
}

int	ft_print_int(int i)
{
	int	d;

	d = get_digits(i);
	if (i < 0)
	{
		ft_write_char('-');
		do_neg(i);
	}
	else
		do_pos(i);
	return (d);
}
