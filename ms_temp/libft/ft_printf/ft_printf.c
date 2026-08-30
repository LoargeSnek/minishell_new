/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 15:00:04 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/10 15:26:24 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_check_conv(const char *str, va_list args)
{
	if (str[0] == 'c')
		return (ft_write_char(va_arg(args, int)));
	if (str[0] == 's')
		return (ft_print_str(va_arg(args, char *)));
	if (str[0] == 'p')
		return (ft_print_ptr(va_arg(args, uintptr_t)));
	if (str[0] == 'd' || str[0] == 'i')
		return (ft_print_int(va_arg(args, int)));
	if (str[0] == 'u')
		return (ft_print_ui(va_arg(args, unsigned int)));
	if (str[0] == 'x')
		return (ft_print_hex(va_arg(args, unsigned int), 32));
	if (str[0] == 'X')
		return (ft_print_hex(va_arg(args, unsigned int), 0));
	if (str[0] == '%')
		return (ft_write_char('%'));
	return (0);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		cc;
	int		i;

	if (str == NULL)
		return (-1);
	cc = 0;
	i = 0;
	va_start(args, str);
	while (str[i] != '\0')
	{
		if (str[i] == '%')
			cc += ft_check_conv(str + (++i), args);
		else
			cc += ft_write_char(str[i]);
		i++;
	}
	va_end(args);
	return (cc);
}
