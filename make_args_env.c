/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_args_env.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:10:57 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/24 13:11:07 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**make_env_array(t_env *env)
{
	char	**envp;
	int		l;

	l = ft_lstsize(env);
	envp = (char **)malloc((l + 1) * sizeof(char *));
	if (!envp)
		return (NULL);
	l = 0;
	while (env != NULL)
	{
		envp[l] = ft_strdup(env->str);
		if (!envp[l])
			return (free_array(envp), NULL);
		l++;
		env = env->next;
	}
	envp[l] = NULL;
	return (envp);
}

static int	count_args(t_data *data)
{
	int	l;

	l = 1;
	while (data != NULL)
	{
		if (data->type == PIPE || data->type == RDOUT
			|| data->type == RDIN || data->type == HEREDOC
			|| data->type == APPEND)
			break ;
		if (data->quotes == NOQUOTES)
			l += wordcount(data->str, ' ');
		else
			l++;
		data = data->next;
	}
	return (l);
}

int	make_arg(t_data *runner, char **args, int *l, int *i)
{
	char	**tmp;

	if (runner->type == PIPE || runner->type == RDOUT
		|| runner->type == RDIN || runner->type == HEREDOC
		|| runner->type == APPEND)
		return (1);
	if (runner->quotes == NOQUOTES && runner->str[0] != '\0')
	{
		tmp = ft_split(runner->str, ' ');
		while (tmp[*i] != NULL)
		{
			args[*l] = ft_strdup(tmp[*i]);
			(*i) += 1;
			if (tmp[*i] == NULL)
				break ;
			(*l) += 1;
		}
		free_array(tmp);
		*i = 0;
	}
	else
		args[*l] = ft_strdup(runner->str);
	return (0);
}

char	**make_args(t_data *data)
{
	t_data	*runner;
	char	**args;
	int		l;
	int		i;

	args = (char **)malloc(count_args(data) * sizeof(char *));
	if (!args)
		return (NULL);
	runner = data;
	i = 0;
	l = 0;
	while (runner != NULL && runner->str[i] != '\0')
	{
		if (make_arg(runner, args, &l, &i) == 1)
			break ;
		if (args && args[l] == NULL)
			return (free_array(args), NULL);
		else if (!args)
			return (NULL);
		l++;
		runner = runner->next;
	}
	args[l] = NULL;
	return (args);
}

char	**make_args_export(t_data *data)
{
	t_data	*runner;
	char	**args;
	int		l;

	args = (char **)malloc(count_args(data) * sizeof(char *));
	if (!args)
		return (NULL);
	runner = data;
	l = 0;
	while (runner != NULL)
	{
		if (runner->type == PIPE || runner->type == RDOUT
			|| runner->type == RDIN || runner->type == HEREDOC
			|| runner->type == APPEND)
			break ;
		args[l] = ft_strdup(runner->str);
		if (!args[l])
			return (free_array(args), NULL);
		l++;
		runner = runner->next;
	}
	args[l] = NULL;
	return (args);
}
