/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 14:16:57 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/03 14:16:59 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*make_fh(int s, char *var)
{
	int		i;
	char	*new;

	i = 0;
	if (s == 0)
		return (NULL);
	new = malloc(s + 1);
	if (!new)
		return (NULL);
	while (i < s)
	{
		new[i] = var[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

char	*make_sh(int e, char *var)
{
	int		i;
	char	*new;

	i = 0;
	if (var[e + 1] == '\0')
		return (NULL);
	new = malloc((ft_strlen(var) - e) + 1);
	if (!new)
		return (NULL);
	e++;
	while (var[e] != '\0')
	{
		new[i] = var[e];
		i++;
		e++;
	}
	new[i] = '\0';
	return (new);
}
