/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:13:15 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/20 18:20:01 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <stdio.h>

void	cmd(char *cmdl, char **args, t_env *env, t_bc bc)
{
	char	**envp;
	int		status;

	envp = make_env_array(env);
	execve(cmdl, args, envp);
	perror(cmdl);
	if (errno == ENOENT)
		status = 127;
	else
		status = 126;
	reset_free_list(bc.data);
	if (args)
		free_array(args);
	if (env)
		freeenv(&env);
	if (envp)
		free_array(envp);
	exit(status);
}
