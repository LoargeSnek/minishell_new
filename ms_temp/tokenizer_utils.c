/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 13:02:43 by anton             #+#    #+#             */
/*   Updated: 2026/09/07 13:14:09 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

// Parameters: word is the current text and part is new text.
// Returns: concatenated text, or NULL on allocation failure.
// Used to join adjacent quoted and unquoted sections.
char	*append_part(char *word, char *part)
{
	char	*new;

	if (!part)
	{
		free(word);
		return (NULL);
	}
	new = ft_strjoin(word, part);
	free(word);
	free(part);
	return (new);
}

// Parameters: input is the command line, i is the current index,
// quotes stores the quote state, and env is used for expansion.
// Returns: the parsed quoted section, or NULL on allocation failure.
// Used to remove quote characters and expand double-quoted text.
char	*parse_quoted_part(char *input, int *i,
		enum e_quotes *quotes, char **env)
{
	char			quote;
	char			*part;
	enum e_quotes	current;
	int				start;

	quote = input[(*i)++];
	current = SQUOTES;
	if (quote == '\"')
		current = DQUOTES;
	if (*quotes == NOQUOTES)
		*quotes = current;
	else if (*quotes != current)
		*quotes = NOQUOTES;
	start = *i;
	while (input[*i] && input[*i] != quote)
		(*i)++;
	part = ft_substr(input, start, *i - start);
	if (current == DQUOTES)
		part = expand(part, env);
	if (input[*i] == quote)
		(*i)++;
	return (part);
}

// Parameters: input is the command line, i is the current index,
// and env is used for expansion.
// Returns: the parsed unquoted section, or NULL on allocation failure.
// Used to read ordinary text until a quote, operator, or whitespace.
char	*parse_plain_part(char *input, int *i, char **env)
{
	char	*part;
	int		start;

	start = *i;
	while (input[*i] && !is_ws(input[*i])
		&& !is_operator(input[*i])
		&& input[*i] != '\'' && input[*i] != '\"')
		(*i)++;
	part = ft_substr(input, start, *i - start);
	return (expand(part, env));
}

// Parameters: input is the command line, i is the current index,
// quotes stores the quote state, and env is used for expansion.
// Returns: one complete word, or NULL on allocation failure.
// Used to combine all adjacent parts into one shell argument.
char	*parse_word(char *input, int *i, enum e_quotes *quotes,
		char **env)
{
	char	*word;
	char	*part;

	word = ft_strdup("");
	if (!word)
		return (NULL);
	while (input[*i] && !is_ws(input[*i]) && !is_operator(input[*i]))
	{
		if (input[*i] == '\'' || input[*i] == '\"')
			part = parse_quoted_part(input, i, quotes, env);
		else
			part = parse_plain_part(input, i, env);
		word = append_part(word, part);
		if (!word)
			return (NULL);
	}
	return (word);
}
