/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 14:20:00 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 14:20:02 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	main_loop(t_env *env, char *arg)
{
	void	*head;
	t_env	*rm;

	head = env;
	while (arg && env != NULL)
	{
		if (env->next && ft_strcmp(env->next->name, arg) == 0)
		{
			rm = env->next;
			if (env->next->next != NULL)
				env->next = env->next->next;
			rm->next = NULL;
			if (env->next->next == NULL)
				env->next = NULL;
			env = head;
			freeenv(&rm);
			break ;
		}
		env = env->next;
	}
}

int	ft_unset(t_env *env, char **args)
{
	int		i;

	i = 0;
	if (!args)
		return (0);
	while (args[i])
	{
		main_loop(env, args[i]);
		i++;
	}
	free_array(args);
	return (0);
}
