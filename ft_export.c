/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 13:19:00 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/25 16:46:12 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	get_vi(char *arg)
{
	int	vi;

	vi = is_valid_identifier(arg);
	if (vi != -1)
	{
		if (find_equals(arg) != 0)
		{
			ft_putstr_fd("minishell: export: `", 2);
			ft_putstr_fd(arg, 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
		}
		return (vi);
	}
	return (-1);
}

static void	actual_export(char *arg, t_env **env)
{
	t_env	*exists;
	char	*name;
	t_env	*tmp;
	t_env	*new;

	name = get_name(arg);
	exists = fetch(name, *env);
	if (exists != NULL)
	{
		free(exists->str);
		free(name);
		exists->str = ft_strdup(arg);
	}
	else
	{
		tmp = ft_lstlast(*env);
		new = ft_lstnew(name, ft_strdup(arg));
		new->ignore = 1;
		if (!tmp)
			*env = new;
		else
			tmp->next = new;
	}
}

static int	main_loop(char **arg, t_env **env)
{
	int	i;
	int	vi;

	i = 0;
	while (arg[i])
	{
		vi = get_vi(arg[i]);
		if (vi != -1)
			return (vi);
		if (islegalenvname(arg[i]))
			return (1);
		actual_export(arg[i], env);
		i++;
	}
	return (0);
}

int	ft_export(char **arg, t_env **env)
{
	int	status;

	if (arg[0] == NULL)
	{
		ft_export_no_args(*env);
		free_array(arg);
		return (0);
	}
	status = main_loop(arg, env);
	free_array(arg);
	return (status);
}
