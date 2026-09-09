/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_main.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 14:20:59 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/30 18:18:18 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	output_main_3(t_bc bc, char **args, int *in_out, int hd)
{
	int	status;

	dup2(in_out[1], 1);
	status = final_run(bc, args, in_out, hd);
	dup2(in_out[1], 1);
	dup2(in_out[0], 0);
	close(in_out[1]);
	close(in_out[0]);
	if (ft_strcmp(bc.data->str, "echo") == 0)
		del_ignores(&bc.env);
	return (status);
}

static int	main_loop_chunk(t_data *data, t_env *env, int *in_out, int hd)
{
	char	**args;
	int		status;
	t_bc	bc;

	status = 0;
	args = NULL;
	bc = make_bc(data, env);
	while (data)
	{
		if (data->type == BUILTIN || data->type == CMD)
		{
			status = is_command(bc, in_out, hd, args);
			if (status == 1)
				return (status);
		}
		else
			status = 127;
		if (!data->next || data->next->type == PIPE)
			break ;
		data = data->next;
	}
	return (status);
}

static void	output_main_2(t_bc bc, int *in_out, int *status, int hd)
{
	char	**args;

	args = NULL;
	while (find_pipe(bc.data) == 1)
	{
		*status = main_loop_chunk(bc.data, bc.env, in_out, hd);
		find_next_cmd(&bc.data);
		dup2(in_out[1], 1);
	}
	*status = output_main_3(bc, args, in_out, hd);
}

void	single_run_prep(t_bc bc, int hd, int *status, char **args)
{
	int		ret;
	int		exitcode;

	exitcode = 0;
	if (ft_strcmp(bc.data->str, "exit") == 0)
	{
		check_rd_exit(bc.data, 'i');
		check_rd_exit(bc.data, 'o');
		if (bc.data->next)
			args = make_args(bc.data->next);
		ret = valid_exit(args, *status, &exitcode);
		free_array(args);
		if (ret != 1)
		{
			reset_free_list(bc.data);
			if (hd != -1 && hd != -2)
				close(hd);
			actual_exit(bc.env, &exitcode, 0);
		}
		else
			*status = ret;
	}
	else
		single_run(bc.data, bc.env, status, hd);
}

int	output_main(t_data *data, t_env *env, int heredoc)
{
	char		**args;
	static int	status = 0;
	int			in_out[2];
	t_bc		bc;

	bc = make_bc(data, env);
	args = NULL;
	if (!data)
		return (0);
	if (find_pipe(data) == 0)
	{
		single_run_prep(bc, heredoc, &status, args);
		return (status);
	}
	in_out[0] = dup(0);
	in_out[1] = dup(1);
	output_main_2(bc, in_out, &status, heredoc);
	if (heredoc != -1 && heredoc != -2)
		close(heredoc);
	return (status);
}
