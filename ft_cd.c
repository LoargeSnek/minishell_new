/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 14:54:08 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/25 16:39:49 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	go_to_home(t_env *env)
{
	t_env	*pwd;
	t_env	*o_pwd;
	t_env	*home;
	char	buf[PATH_MAX];

	home = fetch("HOME", env);
	if (!home)
		return (ft_putstr_fd("minishell: cd: HOME not set\n", 2), 1);
	pwd = fetch("PWD", env);
	o_pwd = fetch("OLDPWD", env);
	if (chdir(get_value(home->str)) == -1)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(get_value(home->str), 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		return (1);
	}
	free(o_pwd->str);
	if (!pwd)
		return (0);
	o_pwd->str = ft_strjoin("OLDPWD=", get_value(pwd->str));
	free(pwd->str);
	pwd->str = ft_strjoin("PWD=", getcwd(buf, PATH_MAX));
	return (0);
}

static void	set_pwd(t_env *pwd)
{
	char	buf[PATH_MAX];

	if (pwd)
	{
		free(pwd->str);
		pwd->str = ft_strjoin("PWD=", getcwd(buf, PATH_MAX));
	}
}

static int	go_to_oldpwd(t_env *env)
{
	char	*tmp;
	t_env	*pwd;
	t_env	*o_pwd;
	char	buf[PATH_MAX];

	o_pwd = fetch("OLDPWD", env);
	if (!o_pwd)
		return (ft_putstr_fd("minishell: cd: OLDPWD not set\n", 2), 0);
	pwd = fetch("PWD", env);
	tmp = custom_get_value(o_pwd->str);
	set_pwd(o_pwd);
	if (tmp == NULL)
		return (1);
	if (chdir(tmp) == -1)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(tmp, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		free(tmp);
		return (1);
	}
	free(tmp);
	set_pwd(pwd);
	ft_printf("%s\n", getcwd(buf, PATH_MAX));
	return (0);
}

static int	regular_cd(char **arg, t_env *env)
{
	t_env	*pwd;
	t_env	*o_pwd;
	char	buf[PATH_MAX];

	pwd = fetch("PWD", env);
	o_pwd = fetch("OLDPWD", env);
	if (o_pwd)
	{
		free(o_pwd->str);
		o_pwd->str = ft_strjoin("OLDPWD=", getcwd(buf, PATH_MAX));
		if (!pwd)
			main_loop_unset(&env, o_pwd->name);
	}
	if (chdir(arg[0]) == -1)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(arg[0], 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		return (1);
	}
	set_pwd(pwd);
	return (0);
}

int	ft_cd(char **arg, t_env *env)
{
	if (!arg[0])
	{
		if (go_to_home(env) != 0)
			return (1);
	}
	else if (arg[1] != NULL)
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (1);
	}
	else if (ft_strncmp(arg[0], "-", 2) == 0)
	{
		if (go_to_oldpwd(env) != 0)
			return (1);
	}
	else
		if (regular_cd(arg, env) != 0)
			return (1);
	return (0);
}
