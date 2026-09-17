/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:13:15 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/24 17:12:49 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cmd(char *cmdl, char **args, t_env *env, t_bc bc)
{
	char	**envp;

	envp = make_env_array(env);
	if (access(cmdl, F_OK | X_OK) == 0)
	{
		execve(cmdl, args, envp);
		reset_free_list(bc.data);
		if (args)
			free_array(args);
		if (env)
			freeenv(&env);
		if (envp)
			free_array(envp);
		exit(127);
	}
	reset_free_list(bc.data);
	if (args)
		free_array(args);
	if (env)
		freeenv(&env);
	if (envp)
		free_array(envp);
	exit(126);
}
