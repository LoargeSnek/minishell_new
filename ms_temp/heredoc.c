/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 12:54:13 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/03 18:10:31 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	stall_main_loop(char **eofs, int i)
{
	char	*input;

	while (1)
	{
		input = readline("heredoc> ");
		if (!input)
			return (-1);
		if (ft_strcmp(input, eofs[i]) == 0)
		{
			free(input);
			break ;
		}
		if (g_signal_global_variable == 1)
		{
			free(input);
			return (-1);
		}
		free(input);
	}
	return (0);
}

static int	stall_heredoc(char **eofs)
{
	int	i;
	int	r;

	i = 0;
	while (eofs[i + 1] != NULL)
	{
		r = stall_main_loop(eofs, i);
		if (r == -1)
			return (-1);
		i++;
	}
	return (i);
}

static int	heredoc2(int squotes, char *input, char **envp, int fd)
{
	if (g_signal_global_variable == 1)
	{
		free(input);
		return (-1);
	}
	if (!squotes)
		input = unwrap(input, envp, NULL);
	write(fd, input, ft_strlen(input));
	write(fd, "\n", 1);
	free(input);
	return (0);
}

static int	heredoc(int squotes, char **eofs, t_env *env)
{
	char	*input;
	char	**envp;
	int		flag;
	int		i;
	int		fd;

	flag = 1;
	fd = open(".heredoc.tmp", O_RDWR | O_CREAT, 0777);
	i = stall_heredoc(eofs);
	envp = make_env_array(env);
	while (i != -1)
	{
		input = readline("heredoc> ");
		if (!input || ft_strcmp(input, eofs[i]) == 0)
		{
			if (input)
				free(input);
			return (freearr(envp), fd);
		}
		if (heredoc2(squotes, input, envp, fd) == -1)
			break ;
	}
	close(fd);
	return (freearr(envp), 0);
}

int	initiate_heredoc(t_data *data, t_env *env)
{
	char	**eofs;
	int		fd;
	t_data	*r;

	r = fetch_last_heredoc(data);
	if (r == NULL)
		return (-2);
	eofs = get_eofs(data);
	fd = heredoc((r->next->quotes == SQUOTES || r->next->quotes == DQUOTES),
			eofs, env);
	if (fd == 0)
	{
		free_eofs(eofs);
		unlink(".heredoc.tmp");
		return (-1);
	}
	close(fd);
	open(".heredoc.tmp", O_RDONLY);
	unlink(".heredoc.tmp");
	free_eofs(eofs);
	return (fd);
}
