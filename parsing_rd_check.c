/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_rd_check.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 13:22:20 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 14:10:27 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minishell.h"

int	is_rd(char c)
{
	if (c == '>' || c == '<')
		return (1);
	return (0);
}

void	find_rd(char *s, int *i)
{
	while (s[*i] != '\0')
	{
		if (!is_in_quotes(s + *i, 0,
				ft_strlen(s)) && is_rd(s[*i]) == 1)
			return ;
		*i += 1;
	}
}

int	c_unexpected(char *s, int i)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	write(2, &s[i], 1);
	if (s[i] == s[i + 1])
		write(2, &s[i + 1], 1);
	ft_putstr_fd("\'\n", 2);
	return (1);
}

int	rd_check_2(char *s, int i)
{
	while (s[i] != '\0')
	{
		find_rd(s, &i);
		if (s[i] == '\0')
			break ;
		i++;
		if (s[i] == s[i - 1])
			i++;
		while (s[i] != '\0' && is_ws(s[i]) == 1)
			i++;
		if (s[i] == '\0')
		{
			ft_putstr_fd("minishell: syntax error near unexpected token "
				"`newline'\n", 2);
			return (1);
		}
		if (s[i] == '|' || is_rd(s[i]) == 1)
			return (c_unexpected(s, i));
	}
	return (0);
}

int	rd_check(char *s)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] != '\0' && is_ws(s[i]) == 1)
		i++;
	if (!is_in_quotes(s + i, 0, ft_strlen(s)) && (s[i] == '<'
			|| (s[i] == '<' && s[i + 1] == '<') || s[i] == '>'
			|| (s[i] == '>' && s[i + 1] == '>') || (s[i] == '>' && s[i + 1]
				== '<') || (s[i] == '<' && s[i + 1] == '>')))
	{
		i++;
		if (s[i] == s[i - 1] || (is_rd(s[i]) == 1 && is_rd(s[i - 1]) == 1))
			i++;
		while (s[i] != '\0' && is_ws(s[i]) == 1)
			i++;
		if (s[i] == '\0')
			return (ft_putstr_fd("minishell: syntax error near unexpected "
					"token `newline'\n", 2), 1);
		if (s[i] == '|' || is_rd(s[i]) == 1)
			return (c_unexpected(s, i));
	}
	return (rd_check_2(s, i));
}
