/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 13:52:09 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/14 06:13:50 by anton            ###   ########.fr       */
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
