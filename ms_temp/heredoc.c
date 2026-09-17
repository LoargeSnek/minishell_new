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

static int	stall_main_loop(t_hd *hds, int squotes, char **envp)
{
	char	*input;

	while (1)
	{
		input = readline("heredoc> ");
		if (!input)
			return (-1);
		if (!squotes)
			input = expand(input, envp);
		if (ft_strcmp(input, hds->eof) == 0)
		{
			free(input);
			break ;
		}
		if (g_signal_global_variable == 1)
		{
			free(input);
			return (-1);
		}
		write(hds->fd, input, ft_strlen(input));
		write(hds->fd, "\n", 1);
		free(input);
	}
	return (0);
}

int	stall_heredoc(t_hd *hds, int squotes, char **envp)
{
	int	r;

	while (hds->next != NULL)
	{
		r = stall_main_loop(hds, squotes, envp);
		if (r == -1)
			return (-1);
		hds = hds->next;
	}
	return (0);
}

static int	heredoc2(char *input, t_hd *hd)
{
	if (g_signal_global_variable == 1)
	{
		free(input);
		return (-1);
	}
	write(hd->fd, input, ft_strlen(input));
	write(hd->fd, "\n", 1);
	free(input);
	return (0);
}

static t_hd	*heredoc(int squotes, t_env *env, t_data *data)
{
	char	*input;
	char	**envp;
	t_hd	*hds;
	int		i;

	hds = NULL;
	envp = make_env_array(env);
	i = stall_and_open(&hds, squotes, data, envp);
	while (i != -1)
	{
		input = readline("heredoc> ");
		if (!squotes)
			input = expand(input, envp);
		if (!input || ft_strcmp(input, last_del(hds)->eof) == 0)
		{
			if (input)
				free(input);
			return (free_array(envp), hds);
		}
		if (heredoc2(input, last_del(hds)) == -1)
			break ;
	}
	destroy_hds(&hds);
	return (free_array(envp), NULL);
}

t_hd	*initiate_heredoc(t_data *data, t_env *env)
{
	t_hd	*hds;
	t_data	*r;

	r = fetch_last_heredoc(data);
	if (r == NULL)
		return (create_empty_hd());
	hds = heredoc((r->next->quotes == SQUOTES || r->next->quotes == DQUOTES),
			env, data);
	if (hds == NULL)
		return (NULL);
	close_fds(hds);
	open_hds(hds);
	free_hds_args(hds);
	return (hds);
}
