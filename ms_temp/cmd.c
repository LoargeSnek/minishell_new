/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:13:15 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/20 20:41:50 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <stdio.h>

void	cmd(char *cmdl, char **args, t_env *env, t_bc bc)
{
	char		**envp;
	struct stat	sb;
	int			status;

	envp = make_env_array(env);
	if (stat(cmdl, &sb) == 0 && S_ISDIR(sb.st_mode))
	{
		ft_putstr_fd(cmdl, STDERR_FILENO);
		ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		status = 126;
	}
	else
	{
		execve(cmdl, args, envp);
		status = errno;
		perror(cmdl);
		if (status == ENOENT)
			status = 127;
		else
			status = 126;
	}
	reset_free_list(bc.data);
	free_array(args);
	freeenv(&env);
	free_array(envp);
	exit(status);
}
