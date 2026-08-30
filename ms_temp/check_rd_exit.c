/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_rd_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:48:47 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/24 17:31:24 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_data	*check_rd_find_redirect(t_data *r, char m)
{
	while (r != NULL)
	{
		if (m == 'b' && (r->type == REDIRIN || r->type == REDIROUT
				|| r->type == APPEND || r->type == HEREDOC || r->type == PIPE))
			break ;
		if (m == 'i' && (r->type == REDIRIN || r->type == HEREDOC
				|| r->type == PIPE))
			break ;
		if (m == 'o' && (r->type == REDIROUT || r->type == APPEND
				|| r->type == PIPE))
			break ;
		r = r->next;
	}
	return (r);
}

static int	check_rd_ifs(t_data *r, int *fd, char m)
{
	int	in_out_flag;

	in_out_flag = -1;
	if (ft_strcmp(r->str, "<") == 0 && (m == 'b' || m == 'i')
		&& access(r->next->str, F_OK | R_OK) != -1)
	{
		*fd = open(r->next->str, O_RDONLY);
		in_out_flag = 0;
	}
	if (ft_strcmp(r->str, ">>") == 0 && (m == 'b' || m == 'o'))
	{
		*fd = open(r->next->str, O_WRONLY | O_APPEND | O_CREAT, 0777);
		in_out_flag = -1;
	}
	if (ft_strcmp(r->str, ">") == 0 && (m == 'b' || m == 'o'))
	{
		*fd = open(r->next->str, O_WRONLY | O_CREAT | O_TRUNC, 0777);
		in_out_flag = -1;
	}
	return (in_out_flag);
}

static void	final_if(int in_out_flag, int fd)
{
	if (in_out_flag != -1)
	{
		dup2(fd, in_out_flag);
		close(fd);
	}
	else if (fd != -1)
		close(fd);
}

void	check_rd_exit(t_data *data, char m)
{
	int	fd;
	int	in_out_flag;

	in_out_flag = -1;
	fd = -1;
	while (data != NULL)
	{
		data = check_rd_find_redirect(data, m);
		if (data == NULL || data->type == PIPE)
			break ;
		if (in_out_flag != -1)
		{
			close(fd);
			fd = -1;
		}
		in_out_flag = check_rd_ifs(data, &fd, m);
		if (in_out_flag == -1)
			break ;
		data = data->next;
	}
	final_if(in_out_flag, fd);
}
