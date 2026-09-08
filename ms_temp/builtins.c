/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 14:15:42 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/28 17:33:35 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	reset_free_list(t_data *data)
{
	while (data->prev != NULL)
		data = data->prev;
	freelist(data);
}



static void	builtin_2(t_data *data, char **args, t_env *env, int *status)
{
	if (args && ft_strcmp(data->str, "export") == 0)
		*status = ft_export(make_args_export(data->next), env);
	if (ft_strcmp(data->str, "env") == 0)
		*status = ft_env(env, args);
	if (args && ft_strcmp(data->str, "cd") == 0)
		*status = ft_cd(args, env);
	if (ft_strcmp(data->str, "pwd") == 0)
		*status = ft_pwd(env);
	if (args && ft_strcmp(data->str, "echo") == 0)
		*status = ft_echo(data);
	if (args && ft_strcmp(data->str, "unset") == 0 && args[0] != NULL)
		*status = ft_unset(env, make_args_export(data->next));
}

int	builtin(t_bc bc, char **args, int child, int hd)
{
	int	status;
	int	exitcode;
	int	ret;

	status = 0;
	exitcode = 0;
	if (args && ft_strcmp(bc.data->str, "exit") == 0)
	{
		ret = valid_exit(args, -1, &exitcode);
		if (ret != 1)
		{
			free_array(args);
			reset_free_list(bc.data);
			if (hd != -1 && hd != -2)
				close(hd);
			actual_exit(bc.env, &exitcode, child);
		}
		else
			status = ret;
	}
	builtin_2(bc.data, args, bc.env, &status);
	return (status);
}
