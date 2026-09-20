/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:04:13 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/20 22:25:06 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	prep_redir2(t_bc bc, int *static_var)
{
	while (bc.data)
	{
		if (bc.data->type == RDIN)
		{
			(*static_var) = check_rd(bc.data, 'i');
			if (*static_var == 1)
				return (1);
		}
		if (bc.data->type == RDOUT || bc.data->type == APPEND)
		{
			(*static_var) = check_rd(bc.data, 'o');
			if (*static_var == 1)
				return (1);
		}
		if (!bc.data->next || bc.data->next->type == PIPE)
			break ;
		bc.data = bc.data->next;
	}
	return (0);
}

int	prep_redir(t_bc bc, int *static_var, t_hd *hd)
{
	while (bc.data->prev != NULL && bc.data->prev->type != PIPE)
		bc.data = bc.data->prev;
	while (bc.data)
	{
		if (bc.data->type == HEREDOC)
		{
			hd = next_hd(hd);
			if (hd != NULL)
				dup2(hd->fd, 0);
			break ;
		}
		if (!bc.data->next || bc.data->next->type == PIPE)
			break ;
		bc.data = bc.data->next;
	}
	while (bc.data->prev != NULL && bc.data->prev->type != PIPE)
		bc.data = bc.data->prev;
	if (prep_redir2(bc, static_var) == 1)
		return (1);
	*static_var = 0;
	return (0);
}

void	single_run_b(t_bc bc, int *static_var, t_hd *hd)
{
	char	**args;

	args = make_args(bc.data->next);
	if (!prep_redir(bc, static_var, hd))
		(*static_var) = builtin(bc, args, 0, hd);
	free_array(args);
}

void	single_run_c(t_bc bc, int *static_var, t_hd *hd, int *fds)
{
	pid_t	goo;
	char	**args;

	args = make_args(bc.data);
	if (!prep_redir(bc, static_var, hd))
	{
		goo = fork();
		if (goo == 0)
		{
			close(fds[0]);
			close(fds[1]);
			close_and_destroy(&hd);
			cmd(bc.data->cmd_path, args, bc.env, bc);
		}
		waitpid(goo, static_var, 0);
	}
	if (WIFEXITED(*static_var))
		*static_var = WEXITSTATUS(*static_var);
	else if (WIFSIGNALED(*static_var))
		*static_var = (WTERMSIG(*static_var));
	free_array(args);
}

static int	has_command(t_data *data)
{
	while (data)
	{
		if (data->type == CMD || data->type == BUILTIN)
			return (1);
		data = data->next;
	}
	return (0);
}

static void	restore_stdio(int *std)
{
	if (std[0] >= 0)
	{
		dup2(std[0], STDIN_FILENO);
		close(std[0]);
		std[0] = -1;
	}
	if (std[1] >= 0)
	{
		dup2(std[1], STDOUT_FILENO);
		close(std[1]);
		std[1] = -1;
	}
}

void	single_run(t_data *data, t_env *env, int *static_var, t_hd *hd)
{
	int		std[2];
	t_bc	bc;
	t_fr_c	fr;

	std[0] = dup(STDIN_FILENO);
	std[1] = dup(STDOUT_FILENO);
	if (std[0] < 0 || std[1] < 0)
	{
		if (std[0] >= 0)
			close(std[0]);
		if (std[1] >= 0)
			close(std[1]);
		return ;
	}
	bc = make_bc(data, env);
	fr = make_fr(NULL, std, hd);
	if (!has_command(data))
		prep_redir(bc, static_var, hd);
	else
	{
		while (data)
		{
			bc.data = data;
			if (single_run_main_loop(bc, static_var, fr, std) == 1)
				break ;
			data = data->next;
		}
	}
	restore_stdio(std);
}
