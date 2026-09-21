/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/21 15:52:57 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include "minishell.h"
#include <unistd.h>

static int	add_operator_token(t_data **head, char *input,
		t_add_token *add_token)
{
	t_data		*new;
	char		*str;
	enum e_type	type;
	int			len;

	len = operator_len(input + add_token->i);
	type = operator_type(input + add_token->i);
	str = ft_substr(input, add_token->i, len);
	new = t_data_new(str, NOQUOTES, type, add_token->env);
	if (!new)
		return (0);
	t_data_add_back(head, new);
	add_token->i += len;
	if (type == PIPE)
		add_token->type = CMD;
	else
		add_token->type = ARG;
	return (1);
}

static void	free_word_fields(char **fields, int start)
{
	while (fields[start])
	{
		free(fields[start]);
		start++;
	}
	free(fields);
}

static int	add_word_tokens(t_data **head, char *input, t_add_token *add)
{
	char			**fields;
	t_data			*new;
	enum e_quotes	quotes;
	int				field;

	quotes = NOQUOTES;
	fields = parse_words(input, &add->i, &quotes, add->env);
	if (!fields)
		return (0);
	field = -1;
	while (field++, fields[field])
	{
		new = t_data_new(fields[field], quotes, add->type, add->env);
		if (!new)
			return (free_word_fields(fields, field + 1), 0);
		fields[field] = NULL;
		t_data_add_back(head, new);
		if (field == 0 && add->type == CMD)
		{
			if (is_builtin(new->str))
				new->type = BUILTIN;
			add->type = ARG;
		}
	}
	return (free(fields), 1);
}

t_data	*tokenizer_main(char *input, char **env)
{
	t_data			*head;
	t_add_token		add_token;
	enum e_type		operator;
	int				command_seen;
	int				expect_redir_target;

	if (!input)
		return (NULL);
	head = NULL;
	add_token.type = CMD;
	add_token.i = 0;
	add_token.env = env;
	command_seen = 0;
	expect_redir_target = 0;
	while (input[add_token.i])
	{
		while (input[add_token.i] && is_ws(input[add_token.i]))
			add_token.i++;
		if (!input[add_token.i])
			break ;
		if (is_operator(input[add_token.i]))
		{
			operator = operator_type(input + add_token.i);
			if (!add_operator_token(&head, input, &add_token))
				return (NULL);
			if (operator == PIPE)
			{
				command_seen = 0;
				expect_redir_target = 0;
			}
			else
				expect_redir_target = 1;
		}
		else
		{
			if (expect_redir_target || command_seen)
				add_token.type = ARG;
			else
				add_token.type = CMD;
			if (!add_word_tokens(&head, input, &add_token))
				return (NULL);
			if (!expect_redir_target)
				command_seen = 1;
			expect_redir_target = 0;
		}
	}
	return (head);
}
