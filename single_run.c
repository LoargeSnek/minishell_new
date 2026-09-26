/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:04:13 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/21 12:57:08 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static int	init_std(int std[2])
{
	std[0] = dup(STDIN_FILENO);
	std[1] = dup(STDOUT_FILENO);
	if (std[0] < 0 || std[1] < 0)
	{
		if (std[0] >= 0)
			close(std[0]);
		if (std[1] >= 0)
			close(std[1]);
		return (0);
	}
	return (1);
}

void	single_run(t_data *data, t_env **env, int *static_var, t_hd *hd)
{
	int		std[2];
	t_bc	bc;
	t_fr_c	fr;

	if (!init_std(std))
		return ;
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
