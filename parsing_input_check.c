/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_input_check.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 13:10:59 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 14:01:50 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	input_check(char *input)
{
	if (input)
	{
		if (quote_check(input) == 1 || pipe_check(input) == 1
			|| rd_check(input) == 1)
			return (1);
	}
	return (0);
}
