/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 14:14:19 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 14:14:21 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_env(t_env *env, char **args)
{
	if (*args)
		return (1);
	while (env != NULL)
	{
		if (env->ignore == 0)
			ft_printf("%s\n", env->str);
		env = env->next;
	}
	return (0);
}
