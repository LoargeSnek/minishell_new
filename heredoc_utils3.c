/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/15 12:34:06 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/15 12:34:08 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_hd	*create_empty_hd(void)
{
	t_hd	*new;

	new = malloc(sizeof(t_hd));
	if (!new)
		return (NULL);
	new->name = NULL;
	new->fd = -1;
	new->eof = NULL;
	new->next = NULL;
	return (new);
}

t_hd	*next_hd(t_hd *hd, t_data *data)
{
	if (find_pipe(data) == 0)
		return (last_del(hd));
	while (hd != NULL)
	{
		if (hd->read == 0)
		{
			hd->read = 1;
			return (hd);
		}
		hd = hd->next;
	}
	return (NULL);
}

void	open_hds(t_hd *hds)
{
	while (hds != NULL)
	{
		hds->fd = open(hds->name, O_RDONLY);
		unlink(hds->name);
		hds = hds->next;
	}
}

void	free_hds_args(t_hd *hds)
{
	while (hds != NULL)
	{
		if (hds->name)
			free(hds->name);
		if (hds->eof)
			free(hds->eof);
		hds = hds->next;
	}
}

void	close_and_destroy(t_hd **hd)
{
	t_hd	*tmp;

	while (*hd != NULL)
	{
		if ((*hd)->fd != -1)
			close((*hd)->fd);
		tmp = *hd;
		*hd = (*hd)->next;
		free(tmp);
		tmp = NULL;
	}
	*hd = NULL;
}
