/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_ext.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 13:12:02 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/14 06:13:16 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*set_variables(char **argv)
{
	argv = NULL;
	return (NULL);
}

void	freelist(t_data **list)
{
	t_data	*tmp;

	while (*list && (*list)->prev != NULL)
		*list = (*list)->prev;
	while (*list != NULL)
	{
		if ((*list)->str)
			free((*list)->str);
		if ((*list)->cmd_path)
			free((*list)->cmd_path);
		tmp = (*list);
		(*list) = (*list)->next;
		free(tmp);
	}
	*list = NULL;
}

int	wordcount(const char *s, char c)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] != c)
		{
			n++;
		}
		while (s[i] != c && s[i])
			i++;
		while (s[i] == c && s[i])
			i++;
	}
	return (n);
}

void	close_hd(t_hd *heredoc)
{
	close_and_destroy(&heredoc);
}
