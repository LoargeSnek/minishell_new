/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_all_is.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 12:34:53 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/01 17:07:44 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalpha(int a)
{
	if (a >= 'a' && a <= 'z')
		return (1);
	if (a >= 'A' && a <= 'Z')
		return (1);
	return (0);
}

int	ft_isdigit(int a)
{
	if (a >= '0' && a <= '9')
		return (1);
	return (0);
}

int	ft_isalnum(int a)
{
	if (a >= 'a' && a <= 'z')
		return (1);
	if (a >= 'A' && a <= 'Z')
		return (1);
	if (a >= '0' && a <= '9')
		return (1);
	return (0);
}

int	ft_isascii(int a)
{
	if (a >= 0 && a <= 127)
		return (1);
	return (0);
}

int	ft_isprint(int a)
{
	if (a >= 32 && a <= 126)
		return (1);
	return (0);
}
/*
#include <stdio.h>

int	main(void)
{
	int	a = '\n';
	printf("1 = yes, 0 = no\nCharacter: %c, int: %i\n", (char )a, a);
	printf("is_alpha: %i\nis_digit: %i\n", ft_isalpha(a), ft_isdigit(a));
	printf("is_alnum: %i\nis_ascii: %i\n", ft_isalnum(a), ft_isascii(a));
	printf("is_print: %i\n", ft_isprint(a));
}*/
