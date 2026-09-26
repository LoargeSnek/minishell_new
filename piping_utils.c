/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   piping_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:08:50 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/21 14:56:22 by asadik           ###   ########.fr       */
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

void	make_pipes_b(t_bc bc, char **args, t_hd *hd)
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

int	make_pips_init(t_bc bc)
{
	if (!bc.data->cmd_path)
	{
		ft_putstr_fd(bc.data->str, STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		return (1);
	}
	return (0);
}

void	make_pipes_c(t_bc bc, char **args, int *fds, t_hd *hd)
{
	pid_t	goo;
	int		p[2];
	int		status;

	status = make_pips_init(bc);
	if (status == 0)
	{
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
				close_and_destroy(&hd);
				cmd(bc.data->cmd_path, args, *bc.env, bc);
			}
		}
		dup2(p[0], 0);
		close(p[0]);
	}
}
