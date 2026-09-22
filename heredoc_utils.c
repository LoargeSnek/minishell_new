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

void	close_fds(t_hd *hds)
{
	while (hds != NULL)
	{
		if (hds->fd != -1 && hds->fd != -2)
			close(hds->fd);
		hds = hds->next;
	}
}

void	destroy_hds(t_hd **hds)
{
	t_hd	*tmp;

	while (*hds != NULL)
	{
		unlink((*hds)->name);
		free((*hds)->name);
		close((*hds)->fd);
		free((*hds)->eof);
		tmp = *hds;
		*hds = (*hds)->next;
		free(tmp);
	}
}

t_data	*get_next_del(t_data *data)
{
	while (data != NULL)
	{
		if (data->type == HEREDOC)
			return (data->next);
		data = data->next;
	}
	return (NULL);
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

int	stall_and_open(t_hd **hds, int squotes, t_data *data, char **envp)
{
	*hds = create_heredocs(data, squotes, envp);
	return (stall_heredoc(*hds, squotes, envp));
}
