/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 16:26:19 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 16:26:31 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	increase_indexes(char *ec, int *i, int *o, int *flag)
{
	while (ec[*i] == ' ' || ec[*i] == '\f' || ec[*i] == '\n' || ec[*i] == '\r'
		|| ec[*i] == '\t' || ec[*i] == '\v')
		*i += 1;
	if (ec[*i] == '-' || ec[*i] == '+')
	{
		if (ec[*i] == '-')
			*flag += 1;
		*i += 1;
	}
	while (ec[*i] == '0')
		*i += 1;
	while (ec[*i] != '\0')
	{
		if (ec[*i] < '0' || ec[*i] > '9')
			break ;
		*i += 1;
		*o += 1;
	}
}

static int	is_valid(char *ec)
{
	int	i;
	int	o;
	int	flag;

	o = 0;
	i = 0;
	flag = 0;
	if (!ec || ec[i] == '\0')
		return (0);
	increase_indexes(ec, &i, &o, &flag);
	if (o > 19)
		return (0);
	if (o == 19)
	{
		if ((!flag && ft_strncmp(&ec[i - 19], "9223372036854775807", 19) > 0)
			|| (flag && ft_strncmp(&ec[i - 19], "9223372036854775808", 19) > 0))
			return (0);
	}
	while (ec[i] == ' ' || ec[i] == '\f' || ec[i] == '\n' || ec[i] == '\r'
		|| ec[i] == '\t' || ec[i] == '\v')
		i++;
	if (ec[i] == '\0')
		return (1);
	return (0);
}

static int	valid_exit_2(char **args, int *exitcode)
{
	if (args[0] && args[1] != NULL)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (1);
	}
	if (args && args[0])
		*exitcode = ft_atoi(args[0]);
	if (!(*exitcode))
	{
		*exitcode = 0;
		return (0);
	}
	if (*exitcode > 255)
		*exitcode = *exitcode % 256;
	return (0);
}

int	valid_exit(char **args, int status, int *exitcode)
{
	if (status != -1)
		*exitcode = status;
	if (*exitcode > 255)
		*exitcode = *exitcode % 256;
	if (!args)
		return (0);
	if ((args[0] && is_valid(args[0]) == 0) || !args[0])
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[0], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		*exitcode = 2;
		return (0);
	}
	return (valid_exit_2(args, exitcode));
}

void	actual_exit(t_env *env, int *exitcode, int child)
{
	freeenv(&env);
	rl_clear_history();
	if (!child)
		write(2, "exit\n", 5);
	close(0);
	close(1);
	close(2);
	exit(*exitcode);
}
