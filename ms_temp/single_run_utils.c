/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_run_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 13:57:57 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/20 18:43:12 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "minishell.h"


int	single_run_main_loop(t_bc bc, int *static_var, t_fr_c fr)
{
	if (bc.data->type == BUILTIN)
	{
		single_run_b(bc, fr.fds, static_var, fr.hd);
		return (1);
	}
	else if (bc.data->type == CMD && ft_strcmp(bc.data->str, ".")
		&& ft_strcmp(bc.data->str, "..") && ft_strcmp(bc.data->str, "/"))
	{
		if (!ft_strchr(bc.data->str, '/') && !bc.data->cmd_path)
		{
			ft_putstr_fd(bc.data->str, STDERR_FILENO);
			ft_putstr_fd(": command not found\n", STDERR_FILENO);
			*static_var = 127;
			return (1);
		}
		single_run_c(bc, fr.fds, static_var, fr.hd);
		return (1);
	}
	return (0);
}
