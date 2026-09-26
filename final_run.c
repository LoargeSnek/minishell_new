/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   final_run.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:06:22 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/21 12:45:54 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	final_run_b(t_bc bc, char **args, t_hd *hd)
{
	int	status;

	status = 0;
	args = make_args(bc.data->next);
	if (!prep_redir(bc, &status, hd))
	{
		status = builtin(bc, args, 1, hd);
	}
	free_array(args);
	return (status);
}

static int	final_run_c(t_bc bc, char **args, t_hd *hd, int *fds)
{
	pid_t	goo;
	int		status;

	status = 0;
	args = make_args(bc.data);
	{
		goo = fork();
		if (goo == 0)
		{
			close(fds[0]);
			close(fds[1]);
			close_and_destroy(&hd);
			cmd(bc.data->cmd_path, args, *bc.env, bc);
		}
		waitpid(goo, &status, 0);
	}
	if (WIFEXITED(status))
		status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		status = WTERMSIG(status);
	free_array(args);
	return (status);
}

void	first_check(t_bc bc, t_fr_c fr, int *status, int *first)
{
	struct stat	sb;

	if (prep_redir(bc, status, fr.hd) == 1)
		*first = 1;
	else
	{
		if (stat(bc.data->str, &sb) != -1 && S_ISDIR(sb.st_mode))
		{
			if (bc.data->type == ARG && *first == 0)
			{
				ft_putstr_fd(bc.data->str, 2);
				ft_putstr_fd(": Is a directory\n", 2);
				*first = 1;
			}
			*status = 126;
		}
		if (bc.data->type == ARG && *first == 0)
		{
			ft_putstr_fd(bc.data->str, 2);
			ft_putstr_fd(": command not found\n", 2);
			*first = 1;
			*status = 127;
		}
	}
	*first = 1;
}

int	final_run_ifs(t_bc bc, t_fr_c fr, int *status)
{
	if (bc.data->type == BUILTIN)
	{
		*status = final_run_b(bc, fr.args, fr.hd);
		return (1);
	}
	else if (bc.data->type == CMD)
	{
		if (prep_redir(bc, status, fr.hd) == 1)
			return (1);
		if (!bc.data->cmd_path)
		{
			ft_putstr_fd(bc.data->str, STDERR_FILENO);
			ft_putstr_fd(": command not found\n", STDERR_FILENO);
			*status = 127;
		}
		else
			*status = final_run_c(bc, fr.args, fr.hd, fr.fds);
		return (1);
	}
	return (0);
}

int	final_run(t_bc bc, char **args, int *fds, t_hd *hd)
{
	int			status;
	t_fr_c		fr;

	status = 0;
	if (!bc.data || bc.data->str[0] == '\0')
		return (0);
	while (bc.data)
	{
		fr = make_fr(args, fds, hd);
		if (final_run_ifs(bc, fr, &status) == 1)
			return (status);
		if (!bc.data->next)
			break ;
		bc.data = bc.data->next;
	}
	if (args)
		free_array(args);
	return (status);
}
