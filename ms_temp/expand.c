/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 12:47:00 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/31 12:47:03 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_del(char c)
{
	if (c == '\0' || c == '\'' || c == '\"' || is_ws(c) == 1 || c == '$' || c == '/')
		return (1);
	return (0);
}

char	*make_exp(char *env)
{
	int		s;
	int		i;
	char	*exp;

	s = 0;
	while (env[s] != '\0' && env[s] != '=')
		s++;
	if (env[s] == '=')
		s++;
	i = 0;
	exp = malloc(ft_strlen(&env[s]) + 1);
	if (!exp)
		return (NULL);
	while (env[s] != '\0')
		exp[i++] = env[s++];
	exp[i] = '\0';
	return (exp);
}

char	*find_in_env(char *var, int s, int e, char **env)
{
	int	i;
	int	l;

	l = (e - s);
	i = 0;
	while (env[i] != NULL)
	{
		if (ft_strncmp(&var[s + 1], env[i], l) == 0 && env[i][l] == '=')
			return (make_exp(env[i]));
		i++;
	}
	return (NULL);
}

char	*make_parts(char *var, int s, int e, char **env)
{
	char	*fh;
	char	*exp;
	char	*sh;
	char	*new;

	fh = make_fh(s, var);
	sh = make_sh(e, var);
	exp = find_in_env(var, s, e, env);
	new = stitch(fh, exp, sh);
	free(var);
	return (new);
}

char	*expand(char *var, char **env)
{
	int	s;
	int	e;

	s = 0;
	if (!var)
		return (NULL);
	while (var[s] != '\0')
	{
		while (var[s] != '\0' && var[s] != '$')
			s++;
		if (var[s] == '\0')
			return (var);
		if (var[s + 1] != '\0' && is_ws(var[s + 1]) == 0)
		{
			e = s + 1;
			while (is_del(var[e]) == 0)
				e++;
			e--;
			var = make_parts(var, s, e, env);
		}
		else
			s++;
	}
	return (var);
}
