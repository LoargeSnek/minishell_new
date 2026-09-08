/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   piping_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:08:50 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/01 22:10:27 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_pipe(t_data *data)
{
	while (data != NULL)
	{
		if (data->type == PIPE)
			return (1);
		data = data->next;
	}
	return (0);
}

void	make_pipes_b(t_bc bc, char **args, int hd)
{
	int	p[2];
	int	status;

	status = 0;
	pipe(p);
	dup2(p[1], 1);
	close(p[1]);
	if (!prep_redir(bc, &status, hd))
		builtin(bc, args, 1, hd);
	dup2(p[0], 0);
	close(p[0]);
}

void	make_pipes_c(t_bc bc, char **args, int *fds, int hd)
{
	pid_t	goo;
	int		p[2];
	int		status;

	status = 0;
	pipe(p);
	dup2(p[1], 1);
	close(p[1]);
	if (!prep_redir(bc, &status, hd))
	{
		goo = fork();
		if (goo == 0)
		{
			close(p[0]);
			close(fds[0]);
			close(fds[1]);
			if (hd != -1 && hd != -2)
				close(hd);
			cmd(bc.data->cmd_path, args, bc.env, bc);
		}
	}
	dup2(p[0], 0);
	close(p[0]);
}
