/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/20 20:57:49 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include "minishell.h"
#include <unistd.h>

// Parameters: head is the token-list address, input is the command line,
// i is the current index, env is the environment, and token_type is updated.
// Returns: 1 on success, otherwise 0.
// Used to create and append one operator token.
static int	add_operator_token(t_data **head, char *input, int *i,
		char **env, enum e_type *token_type)
{
	t_data		*new;
	char		*str;
	enum e_type	type;
	int			len;

	len = operator_len(input + *i);
	type = operator_type(input + *i);
	str = ft_substr(input, *i, len);
	new = t_data_new(str, NOQUOTES, type, env);
	if (!new)
		return (0);
	t_data_add_back(head, new);
	*i += len;
	if (type == PIPE)
		*token_type = CMD;
	else
		*token_type = ARG;
	return (1);
}

// Parameters: fields is the field array and start is the first unowned field.
// Used to free fields that were not transferred to t_data nodes.
static void	free_word_fields(char **fields, int start)
{
	while (fields[start])
	{
		free(fields[start]);
		start++;
	}
	free(fields);
}

// Parameters: head is the token-list address, input is the command line,
// i is the current index, env is the environment, and token_type is updated.
// Returns: 1 on success, otherwise 0.
// Used to create one token for every field in a parsed shell word.
static int	add_word_tokens(t_data **head, char *input, int *i,
		char **env, enum e_type *token_type)
{
	char			**fields;
	t_data			*new;
	enum e_quotes	quotes;
	int				field;

	quotes = NOQUOTES;
	fields = parse_words(input, i, &quotes, env);
	if (!fields)
		return (0);
	field = -1;
	while (field++, fields[field])
	{
		new = t_data_new(fields[field], quotes, *token_type, env);
		if (!new)
			return (free_word_fields(fields, field + 1), 0);
		fields[field] = NULL;
		t_data_add_back(head, new);
		if (field == 0 && *token_type == CMD)
		{
			if (is_builtin(new->str))
				new->type = BUILTIN;
			*token_type = ARG;
		}
	}
	return (free(fields), 1);
}

t_data	*tokenizer_main(char *input, char **env)
{
	t_data			*head;
	enum e_type		token_type;
	enum e_type		operator;
	int				i;
	int				command_seen;
	int				expect_redir_target;

	if (!input)
		return (NULL);
	head = NULL;
	token_type = CMD;
	i = 0;
	command_seen = 0;
	expect_redir_target = 0;
	while (input[i])
	{
		while (input[i] && is_ws(input[i]))
			i++;
		if (!input[i])
			break ;
		if (is_operator(input[i]))
		{
			operator = operator_type(input + i);
			if (!add_operator_token(&head, input, &i, env, &token_type))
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
				token_type = ARG;
			else
				token_type = CMD;
			if (!add_word_tokens(&head, input, &i, env, &token_type))
				return (NULL);
			if (!expect_redir_target)
				command_seen = 1;
			expect_redir_target = 0;
		}
	}
	return (head);
}
