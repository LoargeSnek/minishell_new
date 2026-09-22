/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:28:56 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/22 12:07:49 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal_global_variable = 0;

void	signalhandler(int sig_int)
{
	(void)sig_int;
	g_signal_global_variable = 1;
}

int	signal_exec_handler(void)
{
	if (g_signal_global_variable)
	{
		write(STDOUT_FILENO, "^C\n", 4);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_done = 1;
	}
	return (0);
}

void	signals_and_such(void)
{
	struct sigaction	sa;

	sa.sa_handler = signalhandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	rl_catch_signals = 0;
	rl_event_hook = signal_exec_handler;
}
