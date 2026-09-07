/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/07 13:57:05 by anton            ###   ########.fr       */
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
	return (1);
}

// Parameters: head is the token-list address, input is the command line,
// i is the current index, env is the environment, and token_type is updated.
// Returns: 1 on success, otherwise 0.
// Used to create and append one word, command, or builtin token.
static int	add_word_token(t_data **head, char *input, int *i,
		char **env, enum e_type *token_type)
{
	t_data			*new;
	char			*str;
	enum e_quotes	quotes;

	quotes = NOQUOTES;
	str = parse_word(input, i, &quotes, env);
	new = t_data_new(str, quotes, *token_type, env);
	if (!new)
		return (0);
	t_data_add_back(head, new);
	if (*token_type == CMD)
	{
		if (is_builtin(str))
			new->type = BUILTIN;
		*token_type = ARG;
	}
	return (1);
}

// Parameters: input is the command line and env is the environment.
// Returns: the doubly linked token list, or NULL on failure or NULL input.
// Used as the main entry point for tokenizing commands and operators.
t_data	*tokenizer_main(char *input, char **env)
{
	t_data			*head;
	enum e_type		token_type;
	int				i;

	if (!input)
		return (NULL);
	head = NULL;
	token_type = CMD;
	i = 0;
	while (input[i])
	{
		while (input[i] && is_ws(input[i]))
			i++;
		if (!input[i])
			break ;
		if (is_operator(input[i]))
		{
			if (!add_operator_token(&head, input, &i, env, &token_type))
				return (NULL);
		}
		else if (!add_word_token(&head, input, &i, env, &token_type))
			return (NULL);
	}
	return (head);
}
