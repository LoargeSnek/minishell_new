/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 13:06:45 by anton             #+#    #+#             */
/*   Updated: 2026/09/21 13:51:04 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_parsing.h"
#include "minishell.h"
#include <unistd.h>

int	is_builtin(char *str)
{
	return (ft_strcmp(str, "echo") == 0
		|| ft_strcmp(str, "cd") == 0
		|| ft_strcmp(str, "pwd") == 0
		|| ft_strcmp(str, "export") == 0
		|| ft_strcmp(str, "unset") == 0
		|| ft_strcmp(str, "env") == 0
		|| ft_strcmp(str, "exit") == 0);
}

int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int	operator_len(char *input)
{
	if ((input[0] == '<' && input[1] == '<')
		|| (input[0] == '>' && input[1] == '>'))
		return (2);
	return (1);
}

enum e_type	operator_type(char *input)
{
	if (input[0] == '|')
		return (PIPE);
	if (input[0] == '<' && input[1] == '<')
		return (HEREDOC);
	if (input[0] == '>' && input[1] == '>')
		return (APPEND);
	if (input[0] == '<')
		return (RDIN);
	return (RDOUT);
}
