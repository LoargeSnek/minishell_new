/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helpers_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:34:31 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 15:43:26 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**list_to_arr(t_env *env)
{
	char	**ret;
	int		i;

	i = 0;
	ret = (char **)malloc((ft_lstsize(env) + 1) * sizeof(char *));
	if (!ret)
		return (NULL);
	while (env != NULL)
	{
		ret[i] = ft_strdup(env->str);
		i++;
		env = env->next;
	}
	ret[i] = NULL;
	return (ret);
}

void	free_array(char **env)
{
	int	i;

	i = 0;
	if (!env)
		return ;
	while (env[i] != NULL)
	{
		free(env[i]);
		i++;
	}
	free(env);
}

void	reset_ignore(t_env *env)
{
	while (env)
	{
		env->ignore = 0;
		env = env->next;
	}
}

char	*loop_message(t_env *env)
{
	char	*display;
	char	buf[PATH_MAX];
	char	*tmp;

	tmp = ft_strjoin("minishell> ", getcwd(buf, PATH_MAX));
	if (!getcwd(buf, PATH_MAX) && fetch("PWD", env))
	{
		free(tmp);
		tmp = ft_strjoin("minishell> ", get_value(fetch("PWD", env)->str));
	}
	display = ft_strjoin(tmp, ": ");
	free(tmp);
	return (display);
}

t_env	*default_env(void)
{
	t_env	*first;
	char	buf[PATH_MAX];

	first = ft_lstnew(ft_strdup("PWD"),
			ft_strjoin("PWD=", getcwd(buf, PATH_MAX)));
	if (!first)
		return (NULL);
	first->next = ft_lstnew(ft_strdup("SHLVL"), ft_strdup("SHLVL=1"));
	if (!first->next)
		return (first);
	first->next->next = ft_lstnew(ft_strdup("_"), ft_strdup("_=/usr/bin/env"));
	return (first);
}
