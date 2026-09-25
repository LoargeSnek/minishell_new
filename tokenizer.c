/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/25 15:04:31 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_parsing.h"
#include "minishell.h"
#include <unistd.h>

static t_add_token	tokenizer_init(t_data **head, char **env)
{
	t_add_token		add_token;

	*head = NULL;
	add_token.type = CMD;
	add_token.i = 0;
	add_token.env = env;
	add_token.command_seen = 0;
	add_token.hd_del = 0;
	add_token.expect_redir_target = 0;
	return (add_token);
}

static int	operator_token_util(char *input, t_add_token *add_token,
				t_data **head)
{
	enum e_type	operator;

	operator = operator_type(input + add_token->i);
	if (!add_operator_token(head, input, add_token))
		return (0);
	if (operator == PIPE)
	{
		add_token->command_seen = 0;
		add_token->expect_redir_target = 0;
	}
	else
	{
		if (operator == HEREDOC)
			add_token->hd_del = 1;
		add_token->expect_redir_target = 1;
	}
	return (1);
}

static int	word_token_util(t_add_token *add_token, t_data **head, char *input)
{
	if (add_token->expect_redir_target || add_token->command_seen)
		add_token->type = ARG;
	else
		add_token->type = CMD;
	if (!add_word_tokens(head, input, add_token))
		return (0);
	if (!add_token->expect_redir_target)
		add_token->command_seen = 1;
	add_token->expect_redir_target = 0;
	add_token->hd_del = 0;
	return (1);
}

t_data	*tokenizer_main(char *input, char **env)
{
	t_data			*head;
	t_add_token		add_token;

	if (!input)
		return (NULL);
	add_token = tokenizer_init(&head, env);
	while (input[add_token.i])
	{
		while (input[add_token.i] && is_ws(input[add_token.i]))
			add_token.i++;
		if (!input[add_token.i])
			break ;
		if (is_operator(input[add_token.i]))
		{
			if (!operator_token_util(input, &add_token, &head))
				return (NULL);
		}
		else
		{
			if (!word_token_util(&add_token, &head, input))
				return (NULL);
		}
	}
	return (head);
}
