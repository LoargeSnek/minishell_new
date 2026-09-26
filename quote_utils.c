/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 13:52:09 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 15:07:40 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_in_squotes(char *s, int start, int end)
{
	int	sq;
	int	dq;
	int	i;

	sq = 0;
	dq = 0;
	i = -1;
	while (++i < start)
	{
		if (dq % 2 == 0 && s[i] == '\'')
			sq++;
		if (sq % 2 == 0 && s[i] == '\"')
			dq++;
	}
	while (i <= end)
	{
		if (sq % 2 == 1)
			return (1);
		if (dq % 2 == 0 && s[i] == '\'')
			sq++;
		if (sq % 2 == 0 && s[i] == '\"')
			dq++;
		i++;
	}
	return (0);
}

static int	char_in_quotes_q(char *s, int c, char q)
{
	int	i;
	int	end;

	i = c;
	end = 0;
	while (i++, s[i])
	{
		if (s[i] == q)
		{
			end = 1;
			break ;
		}
	}
	while (c--, c >= 0)
	{
		if (s[c] == q && end)
			return (1);
	}
	return (0);
}


int	char_in_quotes(char *s, int c)
{
	if (!s || c <= 0 || !s[c])
		return (0);
	else
	{
		return (char_in_quotes_q(s, c, '\'')
			|| char_in_quotes_q(s, c, '\"'));
	}
}
