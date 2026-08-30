/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_uint.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 17:38:42 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/07 17:47:41 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	get_digits(unsigned int i)
{
	int	d;

	d = 1;
	while (i >= 10)
	{
		i /= 10;
		d++;
	}
	return (d);
}

static void	do_the_thing(unsigned int i)
{
	if (i >= 10)
	{
		do_the_thing(i / 10);
		i = i % 10;
	}
	ft_write_char(i + 48);
}

int	ft_print_ui(unsigned int i)
{
	int	d;

	d = get_digits(i);
	do_the_thing(i);
	return (d);
}
