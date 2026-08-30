/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:27:40 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/10 15:57:50 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	get_digits(uintptr_t adr)
{
	int	l;

	l = 1;
	while (adr >= 16)
	{
		adr /= 16;
		l++;
	}
	return (l);
}

static void	do_calc(uintptr_t adr)
{
	if (adr >= 16)
	{
		do_calc(adr / 16);
		adr %= 16;
	}
	if (adr >= 10)
		ft_write_char(adr + 87);
	else
		ft_write_char(adr + 48);
}

int	ft_print_ptr(uintptr_t adr)
{
	int	l;

	if (!adr)
	{
		l = write(1, "(nil)", 5);
		return (l);
	}
	l = write(1, "0x", 2);
	l += get_digits(adr);
	do_calc(adr);
	return (l);
}
