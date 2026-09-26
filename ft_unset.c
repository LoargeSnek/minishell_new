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

static void	free_node(t_env *n)
{
	if (n->name)
		free(n->name);
	if (n->str)
		free(n->str);
	free(n);
}

void	main_loop_unset(t_env **env, char *arg)
{
	void	*head;
	t_env	*rm;

	head = *env;
	while (arg && *env != NULL)
	{
		if ((*env)->next && ft_strcmp((*env)->next->name, arg) == 0)
		{
			rm = (*env)->next;
			(*env)->next = (*env)->next->next;
			(*env) = head;
			free_node(rm);
			break ;
		}
		(*env) = (*env)->next;
	}
	(*env) = head;
}

int	ft_unset(t_env **env, char **args)
{
	int		i;

	i = 0;
	if (!args)
		return (0);
	while (args[i])
	{
		main_loop_unset(env, args[i]);
		i++;
	}
	free_array(args);
	return (0);
}
