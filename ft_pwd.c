/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 14:17:08 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 14:17:10 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(t_env *env)
{
	t_env	*pwd;
	char	*cwd;

	pwd = fetch("PWD", env);
	if (!pwd)
		return (0);
	cwd = get_value(pwd->str);
	if (!cwd)
		return (1);
	ft_printf("%s\n", cwd);
	return (0);
}
