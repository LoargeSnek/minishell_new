/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_run_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 13:57:57 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/19 13:58:07 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	first_handler_2(t_data *data, int *first, int *static_var)
{
	if (data->type == ARG && *first == 0 && data->str[0] == '/')
	{
		ft_putstr_fd(data->str, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		*first = 1;
		(*static_var) = 127;
	}
	if (data->type == ARG && *first == 0)
	{
		ft_putstr_fd(data->str, 2);
		ft_putstr_fd(": command not found\n", 2);
		*first = 1;
		(*static_var) = 127;
	}
}

void	first_handler(t_data *data, int *first, int *static_var)
{
	struct stat	sb;

	if (access(data->str, X_OK) == -1 && *first == 0
		&& access(data->str, F_OK) == 0)
	{
		*static_var = 126;
		ft_putstr_fd(data->str, 2);
		ft_putstr_fd(": Permission denied\n", 2);
		*first = 1;
	}
	if (stat(data->str, &sb) != -1 && S_ISDIR(sb.st_mode)
		&& !c_ft_strcmp(data->str, ".") && !c_ft_strcmp(data->str,
			".."))
	{
		if (data->type == ARG && *first == 0)
		{
			ft_putstr_fd(data->str, 2);
			ft_putstr_fd(": Is a directory\n", 2);
			*first = 1;
		}
		(*static_var) = 126;
	}
	first_handler_2(data, first, static_var);
}

int	single_run_main_loop(t_bc bc, int *static_var, t_fr_c fr, int *first)
{
	if (bc.data->type == BUILTIN)
	{
		single_run_b(bc, fr.fds, static_var, fr.hd);
		return (1);
	}
	else if (bc.data->type == CMD && !c_ft_strcmp(bc.data->str, ".")
		&& !c_ft_strcmp(bc.data->str, "..") && !c_ft_strcmp(bc.data->str, "/"))
	{
		single_run_c(bc, fr.fds, static_var, fr.hd);
		return (1);
	}
	else if (!(*first))
	{
		if (bc.data->type != FILENAME && bc.data->type != DELIMITER
			&& prep_redir(bc, static_var, fr.hd))
			*first = 1;
		else
			first_handler(bc.data, first, static_var);
	}
	return (0);
}
