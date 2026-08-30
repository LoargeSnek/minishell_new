/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:28:56 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/18 12:29:00 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal_global_variable;

void	signalhandler(int sig_int)
{
	(void)sig_int;
	if (g_signal_global_variable == 0)
	{
		g_signal_global_variable = 1;
		rl_on_new_line();
		rl_replace_line("", 0);
		ioctl(STDIN_FILENO, TIOCSTI, "\n");
	}
	return ;
}

void	signal_exec_handler(int sig_int)
{
	(void)sig_int;
	write(1, "\n", 1);
}

void	signals_and_such(void)
{
	signal(SIGINT, signalhandler);
	signal(SIGQUIT, SIG_IGN);
}
