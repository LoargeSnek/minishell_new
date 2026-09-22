/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 14:33:36 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/31 14:33:38 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	echo_extended(char *arg, char **args, int mode)
{
	static int	first = 1;
	int			i;

	i = 0;
	if (!mode)
		first = 1;
	if (arg != NULL && mode)
	{
		if (!first)
			write(1, " ", 1);
		first = 0;
		write(1, arg, ft_strlen(arg));
	}
	else if (args != NULL && mode)
	{
		while (args[i])
		{
			if (!first)
				write(1, " ", 1);
			first = 0;
			write(1, args[i], ft_strlen(args[i]));
			i++;
		}
		free_array(args);
	}
}

static t_data	*flag_check(t_data *args, int *flag)
{
	int	o;

	o = 1;
	while (args->str && args->str[0] == '-' && args->str[1] != '\0')
	{
		while (args->str[o])
		{
			if (args->str[o] != ' ' && args->str[o] != '\0'
				&& args->str[o] != 'n')
				break ;
			o++;
		}
		if (args->str[o] != ' ' && args->str[o] != '\0' && args->str[o] != 'n')
			break ;
		*flag = 1;
		args = args->next;
		if (args == NULL)
			break ;
		o = 1;
	}
	return (args);
}

static void	write_nl(int flag)
{
	if (!flag)
		write(1, "\n", 1);
	echo_extended(NULL, NULL, 0);
}

int	ft_echo(t_data *args)
{
	int	i;
	int	flag;

	flag = 0;
	i = 0;
	if (!args || (!args->str && !args->next))
	{
		write(1, "\n", 1);
		return (0);
	}
	if (args->next != NULL)
		args = args->next;
	args = flag_check(args, &flag);
	while (args != NULL && args->type == ARG)
	{
		if (args->quotes == NOQUOTES)
			echo_extended(NULL, ft_split(args->str, ' '), 1);
		else
			echo_extended(args->str, NULL, 1);
		if (args->next == NULL)
			break ;
		args = args->next;
	}
	write_nl(flag);
	return (0);
}
