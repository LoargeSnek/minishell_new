/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_main_misc_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 13:14:30 by flaltens          #+#    #+#             */
/*   Updated: 2026/07/24 13:14:40 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	find_next_cmd(t_data **data)
{
	while ((*data) != NULL)
	{
		if ((*data)->type == PIPE)
		{
			(*data) = (*data)->next;
			break ;
		}
		(*data) = (*data)->next;
	}
}

void	closefds(int p[2], int in, int out)
{
	if (p)
	{
		close(p[1]);
		close(p[0]);
	}
	if (out)
		close(out);
	if (in)
		close(in);
}

int	is_command(t_bc bc, int *in_out, t_hd *hd, char **args)
{
	if (bc.data->type == BUILTIN)
	{
		args = make_args(bc.data->next);
		if (args == NULL)
			return (1);
		make_pipes_b(bc, args, hd);
		free_array(args);
	}
	else if (bc.data->type == CMD)
	{
		args = make_args(bc.data);
		if (args == NULL)
			return (1);
		make_pipes_c(bc, args, in_out, hd);
		free_array(args);
	}
	return (0);
}

void	del_tmp(t_env **tmp)
{
	free((*tmp)->name);
	free((*tmp)->str);
	free(*tmp);
}

void	del_ignores(t_env **env)
{
	t_env	*tmp;
	t_env	*r;

	while (*env != NULL && (*env)->ignore == 1)
	{
		tmp = *env;
		*env = (*env)->next;
		del_tmp(&tmp);
	}
	if (*env == NULL)
		return ;
	r = *env;
	while (r->next != NULL)
	{
		if (r->next->ignore == 1)
		{
			tmp = r->next;
			r->next = r->next->next;
			free(tmp->name);
			free(tmp->str);
			free(tmp);
		}
		else
			r = r->next;
	}
}
