/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bc_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 13:38:03 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/18 13:38:07 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_bc	make_bc(t_data *data, t_env **env)
{
	t_bc	bc;

	bc.data = data;
	bc.env = env;
	return (bc);
}

t_fr_c	make_fr(char **args, int *fds, t_hd *hd)
{
	t_fr_c	fr;

	fr.args = args;
	fr.fds = fds;
	fr.hd = hd;
	return (fr);
}
