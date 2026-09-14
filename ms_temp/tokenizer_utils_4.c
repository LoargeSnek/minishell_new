/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_4.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 06:02:54 by anton             #+#    #+#             */
/*   Updated: 2026/09/14 06:13:38 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

// Parameters: input is the expanded unquoted text.
// Returns: the number of whitespace-separated words in input.
int	count_split_words(char *input)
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
void	free_split_words(char **words, int count)
{
	while (count > 0)
	{
		count--;
		free(words[count]);
	}
	free(words);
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
