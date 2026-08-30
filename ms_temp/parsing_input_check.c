/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_input_check.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 13:10:59 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/25 13:11:01 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	input_check(char *input)
{
	if (quote_check(input) == 1 || pipe_check(input) == 1 || rd_check(input) == 1)
		return (1);
	return (0);
}