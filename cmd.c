/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:13:15 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/21 13:45:58 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <stdio.h>

int	path_is_dir(char *path)
{
	struct stat	sb;

	if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode))
	{
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		return (126);
	}
	return (1);
}

void	cmd(char *cmdl, char **args, t_env *env, t_bc bc)
{
	char		**envp;
	int			status;

	signal(SIGQUIT, SIG_DFL);
	envp = make_env_array(env);
	status = path_is_dir(cmdl);
	if (status == 1)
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
