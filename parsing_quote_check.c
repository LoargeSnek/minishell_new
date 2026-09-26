/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_quote_check.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 13:22:30 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 13:37:51 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	quote_check(char *input)
{
	int	sq;
	int	dq;
	int	i;

	if (!input)
		return (0);
	i = 0;
	sq = 0;
	dq = 0;
	while (input[i] != '\0')
	{
		if (input[i] == '\'' && dq % 2 == 0)
			sq++;
		if (input[i] == '\"' && sq % 2 == 0)
			dq++;
		i++;
	}
	if (sq % 2 == 1 || dq % 2 == 1)
	{
		write(2, "Syntax error: missing quote\n", 29);
		return (1);
	}
	return (0);
}
