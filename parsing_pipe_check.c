/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_pipe_check.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 13:22:09 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 13:38:24 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_ws(char c)
{
	if (c == ' ' || c == '\f' || c == '\n' || c == '\r' || c == '\t'
		|| c == '\v')
		return (1);
	return (0);
}

void	skip_quotes(char *input, int *i, char q)
{
	while (input[*i] != '\0')
	{
		if (input[*i] == q)
		{
			(*i)++;
			return ;
		}
		(*i) += 1;
	}
}

int	pipe_check_2(char *input, int *i)
{
	if (input[*i] == '|')
	{
		*i += 1;
		while (input[*i] != '\0' && input[*i] != '|')
		{
			if ((input[*i] > 32 && input[*i] < 124) || (input[*i] > 124
					&& input[*i] < 127))
				return (0);
			*i += 1;
		}
		ft_putstr_fd("minishell: syntax error near unexpected token `|'\n", 2);
		return (1);
	}
	else
		*i += 1;
	return (0);
}

int	pipe_check(char *input)
{
	int	i;

	i = 0;
	if (!input)
		return (0);
	while (input[i] != '\0' && is_ws(input[i]) == 1)
		i++;
	if (input[i] == '|')
	{
		ft_putstr_fd("minishell: syntax error near unexpected token `|'\n", 2);
		return (1);
	}
	while (input[i] != '\0')
	{
		if (input[i] == '\'' || input[i] == '\"')
			skip_quotes(input, &i, input[i]);
		else
			if (pipe_check_2(input, &i) == 1)
				return (1);
	}
	return (0);
}
