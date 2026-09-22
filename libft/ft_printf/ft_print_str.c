/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 16:38:45 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/07 16:41:07 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_str(char *str)
{
	int	i;

	if (!str)
	{
		i = write(1, "(null)", 6);
		return (i);
	}
	i = 0;
	while (str[i] != '\0')
		i += ft_write_char(str[i]);
	return (i);
}
