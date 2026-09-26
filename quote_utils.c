/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 13:52:09 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 14:01:24 by asadik           ###   ########.fr       */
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

int	is_in_dquotes(char *s, int start, int end)
{
	int	sq;
	int	dq;
	int	i;

	sq = 0;
	dq = 0;
	i = -1;
	while (++i < start)
	{
		if (sq % 2 == 0 && s[i] == '\"')
			dq++;
		if (dq % 2 == 0 && s[i] == '\'')
			sq++;
	}
	while (i <= end)
	{
		if (dq % 2 == 1)
			return (1);
		if (sq % 2 == 0 && s[i] == '\"')
			dq++;
		if (dq % 2 == 0 && s[i] == '\'')
			sq++;
		i++;
	}
	return (0);
}

int	is_in_quotes(char *s, int start, int end)
{
	return (is_in_squotes(s, start, end)
		|| is_in_dquotes(s, start, end));
}
