/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_4.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 06:02:54 by anton             #+#    #+#             */
/*   Updated: 2026/09/25 15:00:50 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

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

void	free_split_words(char **words, int count)
{
	while (count > 0)
	{
		count--;
		free(words[count]);
	}
	free(words);
}

char	*parse_quoted_part(char *input, int *i,
		enum e_quotes *quotes, char **env, int hd_del)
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
	if (current == DQUOTES && !hd_del)
		part = expand(part, env);
	if (input[*i] == quote)
		(*i)++;
	return (part);
}
