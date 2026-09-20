/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 12:47:00 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/20 14:48:43 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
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
	while (var && var[s] != '\0')
	{
		while (var[s] != '\0' && var[s] != '$')
			s++;
		if (var[s] == '\0')
			return (var);
		if (is_var_char(var[s + 1]))
		{
			e = s + 1;
			while (is_var_char(var[e]))
				e++;
			e--;
			var = make_parts(var, s, e, env);
		}
		else
			s++;
	}
	return (var);
}
