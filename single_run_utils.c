/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_run_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 13:57:57 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/21 13:39:10 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minishell.h"

int	single_run_main_loop(t_bc bc, int *static_var, t_fr_c fr, int *std)
{
	if (bc.data->type == BUILTIN)
	{
		single_run_b(bc, static_var, fr.hd);
		return (1);
	}
	else if (bc.data->type == CMD)
	{
		if (!bc.data->cmd_path)
		{
			ft_putstr_fd(bc.data->str, STDERR_FILENO);
			ft_putstr_fd(": command not found\n", STDERR_FILENO);
			*static_var = 127;
			return (1);
		}
		single_run_c(bc, static_var, fr.hd, std);
		return (1);
	}
	return (0);
}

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
			hd = next_hd(hd, bc.data);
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
			cmd(bc.data->cmd_path, args, *bc.env, bc);
		}
		waitpid(goo, static_var, 0);
		if (g_signal_global_variable == 1)
			write(1, "\n", 1);
	}
	if (WIFEXITED(*static_var))
		*static_var = WEXITSTATUS(*static_var);
	else if (WIFSIGNALED(*static_var))
		*static_var = (WTERMSIG(*static_var));
	free_array(args);
}
