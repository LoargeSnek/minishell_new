/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 13:16:09 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 13:16:12 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_value(char *arg)
{
	int	i;

	i = 0;
	if (!arg)
		return (NULL);
	while (arg[i] != '=')
		i++;
	i++;
	return (&arg[i]);
}

char	*get_name(char *arg)
{
	char	*str;
	int		l;

	l = 0;
	if (!arg)
		return (NULL);
	while (arg[l] && arg[l] != '=')
		l++;
	str = malloc((l + 1) * sizeof(char));
	if (!str)
		return (NULL);
	l = 0;
	while (arg[l] && arg[l] != '=')
	{
		str[l] = arg[l];
		l++;
	}
	str[l] = '\0';
	return (str);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] != '\0')
	{
		if (s1[i] != s2[i])
			return (s1[i] - s2[i]);
		i++;
	}
	if (s1[i] != s2[i])
		return (s1[i] - s2[i]);
	return (0);
}

t_env	*fetch(char *name, t_env *env)
{
	if (!name)
		return (NULL);
	while (env != NULL)
	{
		if (ft_strcmp(name, env->name) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}
