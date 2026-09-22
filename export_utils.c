/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 13:39:51 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 13:39:53 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(char *s)
{
	int	i;

	i = 0;
	if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')
			|| (s[i] == '_')))
		return (1);
	while (s[i] != '\0' && ((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a'
				&& s[i] <= 'z') || (s[i] == '_') || (s[i] >= '0'
				&& s[i] <= '9')))
		i++;
	if (!(s[i] == '\0' || s[i] == '='))
		return (1);
	while (s[i] != '\0' && s[i] != '=')
		i++;
	if (s[i] == '\0' && i != 0)
		return (0);
	return (-1);
}

int	isenvname(char c, int mode)
{
	if (mode == 0)
	{
		if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'))
			return (1);
	}
	else if (mode == 1)
	{
		if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0'
					&& c <= '9') || c == '_'))
			return (1);
	}
	return (0);
}

int	islegalenvname(char *s)
{
	int	i;

	i = 0;
	if (s[i] && !isenvname(s[i], 0))
	{
		if (isenvname(s[i], 0))
			return (1);
		while (s[i] && !isenvname(s[i], 1))
		{
			if (isenvname(s[i], 1))
				return (1);
			i++;
		}
	}
	return (0);
}

int	find_equals(char *arg)
{
	int	i;
	int	e;

	i = 0;
	e = 0;
	if (!(arg[i] >= 'a' && arg[i] <= 'z') && !(arg[i] >= 'A' && arg[i] <= 'Z'))
		return (1);
	while (arg[i] != '\0')
	{
		if (arg[i] == '=')
			e++;
		i++;
	}
	return (e);
}
