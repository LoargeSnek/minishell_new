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

void	cmd(char *cmd, char **args, t_env *env)
{
	char	**envp;

	envp = make_env_array(env);
	if (access(cmd, F_OK | X_OK) == 0)
	{
		execve(cmd, args, envp);
		exit(127);
	}
	exit(126);
}
