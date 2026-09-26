/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:29:15 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/25 16:29:49 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	freeenv_helper(t_env ***stack)
{
	void	*rm;

	while ((**stack) != NULL)
	{
		rm = (**stack);
		if ((**stack)->name)
			free((**stack)->name);
		if ((**stack)->str)
			free((**stack)->str);
		if ((**stack)->next != NULL)
		{
			(**stack) = (**stack)->next;
			free(rm);
		}
		else
		{
			free(**stack);
			(**stack) = NULL;
		}
	}
}

void	freeenv(t_env **list)
{
	if ((*list) != NULL)
		freeenv_helper(&list);
	return ;
}

static char	*get_envp(char **envp, int index)
{
	char	*str;
	int		l;

	l = 0;
	if (!envp || !(*envp))
		return (NULL);
	while (envp[index] && envp[index][l] != '=')
		l++;
	str = malloc((l + 1) * sizeof(char));
	if (!str)
		return (NULL);
	l = 0;
	while (envp[index][l] != '=')
	{
		str[l] = envp[index][l];
		l++;
	}
	str[l] = '\0';
	return (str);
}

static void	increase_shlvl(t_env *env)
{
	char	*n;
	int		i;

	n = get_value(env->str);
	i = ft_atoi(n);
	i++;
	free(env->str);
	n = ft_itoa(i);
	env->str = ft_strjoin("SHLVL=", n);
	free(n);
}

t_env	*create_env_list(char **envp)
{
	t_env	*first;
	int		i;

	if (!envp || !(*envp))
		return (default_env());
	i = 0;
	first = ft_lstnew(get_envp(envp, i), strdup(envp[i]));
	if (!first)
		return (NULL);
	i++;
	while (envp[i] != NULL)
	{
		ft_lstadd_back(&first, ft_lstnew(get_envp(envp, i),
				ft_strdup(envp[i])));
		if (ft_strcmp(ft_lstlast(first)->name, "SHLVL") == 0)
			increase_shlvl(ft_lstlast(first));
		i++;
	}
	return (first);
}
