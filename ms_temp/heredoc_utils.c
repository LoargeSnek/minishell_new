/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 12:57:56 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/10 13:51:35 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_eofs(char **eofs)
{
	int	i;

	i = 0;
	if (!eofs)
		return ;
	while (eofs[i] != NULL)
	{
		free(eofs[i]);
		i++;
	}
	free(eofs);
}

static int	count_eofs(t_data *data)
{
	int	words;

	words = 0;
	while (data)
	{
		if (data->type == HEREDOC)
			words++;
		data = data->next;
	}
	return (words);
}

char	**get_eofs(t_data *data)
{
	char	**eofs;
	t_data	*runner;
	int		i;
	int		words;

	words = count_eofs(data->next);
	eofs = (char **)malloc((words + 1) * sizeof(char *));
	if (!eofs)
		return (NULL);
	runner = data;
	i = 0;
	while (runner)
	{
		if (runner->type == HEREDOC && runner->next)
		{
			eofs[i] = ft_strdup(runner->next->str);
			if (!eofs[i])
				return (free_array(eofs), NULL);
			i++;
		}
		runner = runner->next;
	}
	eofs[i] = NULL;
	return (eofs);
}

t_data	*fetch_last_heredoc(t_data *data)
{
	while (data && data->next)
		data = data->next;
	while (data)
	{
		if (data->type == HEREDOC)
			return (data);
		data = data->prev;
	}
	return (NULL);
}

void	stall_and_open(int *fd, int *i, char **eofs)
{
	*fd = open(".heredoc.tmp", O_RDWR | O_CREAT, 0777);
	*i = stall_heredoc(eofs);
}
