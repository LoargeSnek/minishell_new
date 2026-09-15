/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 06:01:06 by anton             #+#    #+#             */
/*   Updated: 2026/09/14 06:09:49 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

void	split_unquoted_init(int *word_count, char *input,
		int *start, int *count)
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
char	**parse_plain_part(char *input, int *i, char **env)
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
