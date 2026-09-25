/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_3.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 06:01:06 by anton             #+#    #+#             */
/*   Updated: 2026/09/25 15:02:11 by asadik           ###   ########.fr       */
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

void	*split_unqouted_init(char *input, int *word_count,
			int *count, int *start)
{
	t_split_result	*result;

	result = malloc(sizeof(t_split_result));
	if (!result)
		return (free(input), NULL);
	result->leading_ws = (input[0] && is_ws(input[0]));
	result->trailing_ws = (ft_strlen(input) > 0
			&& is_ws(input[ft_strlen(input) - 1]));
	*word_count = count_split_words(input);
	result->parts = malloc(sizeof(char *) * (*word_count + 1));
	if (!result->parts)
		return (free(result), free(input), NULL);
	*count = 0;
	*start = 0;
	return (result);
}

static t_split_result	*split_unquoted(char *input)
{
	t_split_result	*result;
	int				word_count;
	int				count;
	int				start;
	int				end;

	result = split_unqouted_init(input, &word_count, &count, &start);
	if (!result)
		return (NULL);
	while (input[start] && count < word_count)
	{
		while (input[start] && is_ws(input[start]))
			start++;
		end = start;
		while (input[end] && !is_ws(input[end]))
			end++;
		result->parts[count] = ft_substr(input, start, end - start);
		if (!result->parts[count])
			return (free_split_words(result->parts, count),
				free(result), free(input), NULL);
		count++;
		start = end;
	}
	return (result->parts[count] = NULL, free(input), result);
}

t_split_result	*parse_plain_part(char *input, int *i, char **env, int hd_del)
{
	char	*part;
	int		start;

	start = *i;
	while (input[*i] && !is_ws(input[*i])
		&& !is_operator(input[*i])
		&& input[*i] != '\'' && input[*i] != '\"')
		(*i)++;
	part = ft_substr(input, start, *i - start);
	if (!hd_del)
		part = expand(part, env);
	if (!part)
		return (NULL);
	return (split_unquoted(part));
}
