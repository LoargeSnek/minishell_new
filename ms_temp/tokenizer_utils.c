/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 13:02:43 by anton             #+#    #+#             */
/*   Updated: 2026/09/14 05:51:31 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

// Parameters: input is the command line, i is the current index,
// quotes stores the quote state, and env is used for expansion.
// Returns: the parsed quoted section, or NULL on allocation failure.
// Used to remove quote characters and expand double-quoted text.
static char	*parse_quoted_part(char *input, int *i,
		enum e_quotes *quotes, char **env)
{
	char			quote;
	char			*part;
	enum e_quotes	current;
	int				start;

	quote = input[(*i)++];
	if (quote == '\'')
		current = SQUOTES;
	else
		current = DQUOTES;
	if (current == SQUOTES || *quotes == NOQUOTES)
		*quotes = current;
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

// Parameters: input is the expanded unquoted text.
// Returns: the number of whitespace-separated words in input.
static int	count_split_words(char *input)
{
	int	count;

	count = 0;
	while (*input)
	{
		while (*input && is_ws(*input))
			input++;
		if (!*input)
			break ;
		count++;
		while (*input && !is_ws(*input))
			input++;
	}
	return (count);
}

// Parameters: words is a partially initialized string array,
// and count is the number of allocated strings.
// Used to free an array after an allocation failure.
static void	free_split_words(char **words, int count)
{
	while (count > 0)
	{
		count--;
		free(words[count]);
	}
	free(words);
}

void	split_unquoted_init(int *word_count, char *input, int *start, int *count)
{
	*word_count = count_split_words(input);
	*count = 0;
	*start = 0;
}

// Parameters: input is expanded unquoted text.
// Returns: a NULL-terminated array of split words, or NULL on failure.
// Used to perform unquoted expansion word splitting on whitespace.
static char	**split_unquoted(char *input)
{
	char	**words;
	int		count;
	int		start;
	int		end;
	int		word_count;

	split_unquoted_init(&word_count, input, &start, &count);
	words = malloc(sizeof(char *) * (word_count + 1));
	if (!words)
		return (free(input), NULL);
	while (input[start] && count < word_count)
	{
		while (input[start] && is_ws(input[start]))
			start++;
		end = start;
		while (input[end] && !is_ws(input[end]))
			end++;
		words[count] = ft_substr(input, start, end - start);
		if (!words[count])
			return (free_split_words(words, count), free(input), NULL);
		count++;
		start = end;
	}
	words[count] = NULL;
	return (free(input), words);
}

// Parameters: input is the command line, i is the current index,
// and env is used for expansion.
// Returns: the parsed unquoted section, or NULL on allocation failure.
// Used to read ordinary text until a quote, operator, or whitespace.
static char	**parse_plain_part(char *input, int *i, char **env)
{
	char	*part;
	int		start;

	start = *i;
	while (input[*i] && !is_ws(input[*i])
		&& !is_operator(input[*i])
		&& input[*i] != '\'' && input[*i] != '\"')
		(*i)++;
	part = ft_substr(input, start, *i - start);
	part = expand(part, env);
	if (!part)
		return (NULL);
	return (split_unquoted(part));
}

// Parameters: fields is the field array and part is text to append.
// Returns: 1 on success, otherwise 0 on allocation failure.
// Used to append text to the currently active field.
static int	append_to_last(char **fields, int count, char *part)
{
	char	*joined;

	joined = ft_strjoin(fields[count - 1], part);
	if (!joined)
		return (0);
	free(fields[count - 1]);
	free(part);
	fields[count - 1] = joined;
	return (1);
}

// Parameters: fields is the field-array address, count is its length,
// and part is a new field to append.
// Returns: 1 on success, otherwise 0 on allocation failure.
// Used to add one new field created by unquoted word splitting.
static int	add_field(char ***fields, int *count, char *part)
{
	char	**new_fields;
	int		i;

	new_fields = malloc(sizeof(char *) * (*count + 2));
	if (!new_fields)
		return (0);
	i = 0;
	while (i < *count)
	{
		new_fields[i] = (*fields)[i];
		i++;
	}
	new_fields[*count] = part;
	new_fields[*count + 1] = NULL;
	free(*fields);
	*fields = new_fields;
	(*count)++;
	return (1);
}


// Parameters: fields is the field-array address, count is its length,
// and parts contains the fields produced by an unquoted expansion.
// Returns: 1 on success, otherwise 0 on allocation failure.
// Used to merge split unquoted fields with the current complete word.
static int	merge_plain_parts(char ***fields, int *count, char **parts)
{
	int	i;

	if (!parts)
		return (1);
	else if(!parts[0])
		return (free(parts), 1);
	if (!append_to_last(*fields, *count, parts[0]))
		return (0);
	i = 1;
	while (parts[i])
	{
		if (!add_field(fields, count, parts[i]))
			return (0);
		i++;
	}
	free(parts);
	return (1);
}

// Parameters: fields is the field-array address and count stores its length.
// Returns: 1 on success, otherwise 0 on allocation failure.
// Used to initialize the field array for one parsed shell word.
int	parse_words_init(char ***fields, int *count)
{
	*fields = malloc(sizeof(char *) * 2);
	if (!*fields)
		return (0);
	(*fields)[0] = ft_strdup("");
	if (!(*fields)[0])
	{
		free(*fields);
		*fields = NULL;
		return (0);
	}
	(*fields)[1] = NULL;
	*count = 1;
	return (1);
}

// Parameters: input is the command line, i is the current index,
// quotes stores the quote state, and env is used for expansion.
// Returns: an array of complete fields, or NULL on allocation failure.
// Used to parse one shell word and preserve field splitting and concatenation.
char	**parse_words(char *input, int *i, enum e_quotes *quotes,
		char **env)
{
	char	**fields;
	char	**parts;
	char	*part;
	int		count;

	if (!parse_words_init(&fields, &count))
		return (NULL);
	while (input[*i] && !is_ws(input[*i]) && !is_operator(input[*i]))
	{
		if (input[*i] == '\'' || input[*i] == '\"')
		{
			part = parse_quoted_part(input, i, quotes, env);
			if (!part || !append_to_last(fields, count, part))
				return (NULL);
		}
		else
		{
			parts = parse_plain_part(input, i, env);
			if (!merge_plain_parts(&fields, &count, parts))
				return (NULL);
		}
	}
	return (fields);
}
