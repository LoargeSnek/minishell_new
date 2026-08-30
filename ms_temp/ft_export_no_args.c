/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_no_args.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 13:21:54 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 13:21:57 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	saved(char **sorted, int chars, char *name)
{
	int	i;

	i = 0;
	while (i < chars)
	{
		if (ft_strcmp(sorted[i], name) == 0)
			return (1);
		i++;
	}
	return (0);
}

static void	free_sorted(char **sorted, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		free(sorted[i]);
		i++;
	}
	free(sorted);
}

t_env	*fetch_next_lowest(t_env *env, char **sorted, int i)
{
	t_env	*lowest;
	t_env	*runner;

	lowest = env;
	while (saved(sorted, i, lowest->str) == 1)
		lowest = lowest->next;
	runner = lowest->next;
	while (runner != NULL)
	{
		if (ft_strcmp(lowest->name, runner->name) > 0 && saved(sorted, i,
				runner->str) == 0)
			lowest = runner;
		runner = runner->next;
	}
	return (lowest);
}

char	**sort_env(t_env *env)
{
	char	**sorted;
	t_env	*lowest;
	int		l;
	int		i;

	l = ft_lstsize(env);
	sorted = (char **)malloc((l + 1) * sizeof(char *));
	if (!sorted)
		return (NULL);
	i = 0;
	while (i < l)
	{
		lowest = fetch_next_lowest(env, sorted, i);
		sorted[i] = ft_strdup(lowest->str);
		i++;
	}
	sorted[i] = NULL;
	return (sorted);
}

void	ft_export_no_args(t_env *env)
{
	char	**sorted;
	char	*tmp;
	int		i;

	sorted = sort_env(env);
	if (sorted == NULL)
		return ;
	i = 0;
	while (sorted[i] != NULL)
	{
		tmp = get_name(sorted[i]);
		if (tmp[0] != '_')
			ft_printf("declare -x %s=\"%s\"\n", tmp, get_value(sorted[i]));
		free(tmp);
		i++;
	}
	free_sorted(sorted, i);
}
