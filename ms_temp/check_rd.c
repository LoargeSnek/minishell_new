/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_rd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:01:48 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/30 19:15:32 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parsing.h"

/*static t_data	*check_rd_find_redirect(t_data *r, char m)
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
}*/

static void	check_rd_outs(t_data *r, int *fd, int *status, int *in_out_flag)
{
	if (r->type == APPEND)
	{
		if (r->next->str[0] == '\0')
			*status = 1;
		else
			*fd = open(r->next->str, O_WRONLY | O_APPEND | O_CREAT, 0777);
		*in_out_flag = 1;
	}
	if (r->type == REDIROUT)
	{
		if (r->next->str[0] == '\0')
			*status = 1;
		else
			*fd = open(r->next->str, O_WRONLY | O_CREAT | O_TRUNC, 0777);
		*in_out_flag = 1;
	}
}

static int	check_rd_ifs(t_data *r, int *fd, char m, int *status)
{
	int	in_out_flag;

	in_out_flag = -1;
	if (r->type == REDIRIN && (m == 'b' || m == 'i') && access(r->next->str,
			F_OK | R_OK) != -1)
	{
		*fd = open(r->next->str, O_RDONLY);
		in_out_flag = 0;
	}
	if (m == 'b' || m == 'o')
		check_rd_outs(r, fd, status, &in_out_flag);
	if (*fd < 0)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(r->next->str, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		*status = 1;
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
}

int	check_rd(t_data *data, char m)
{
	int	fd;
	int	in_out_flag;
	int	status;

	in_out_flag = -1;
	fd = -1;
	status = 0;
	if (data == NULL || data->type == PIPE)
		return (0);
	else if (data->type == APPEND || data->type == REDIRIN
		|| data->type == REDIROUT)
		in_out_flag = check_rd_ifs(data, &fd, m, &status);
	if (in_out_flag != -1 && status != 1)
	{
		final_if(in_out_flag, fd);
		return (status);
	}
	return (status);
}
