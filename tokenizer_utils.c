/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 13:02:43 by anton             #+#    #+#             */
/*   Updated: 2026/09/22 10:16:25 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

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

int	parts_into_fields(char ***fields, int *count, char **parts, int *i)
{
	if (!append_to_last(*fields, *count, parts[0]))
		return (0);
	*i = 1;
	while (parts[*i])
	{
		if (!add_field(fields, count, parts[*i]))
			return (0);
		*i = *i + 1;
	}
	return (1);
}

static int	merge_plain_parts(char ***fields, int *count,
		t_split_result *result)
{
	char	**parts;
	int		i;

	if (!result)
		return (1);
	parts = result->parts;
	if (result->leading_ws && (*fields)[*count - 1][0] != '\0')
	{
		if (!add_field(fields, count, ft_strdup("")))
			return (0);
	}
	if (parts && parts[0])
	{
		if (!parts_into_fields(fields, count, parts, &i))
			return (0);
	}
	if (result->trailing_ws
		&& (*fields)[*count - 1][0] != '\0')
	{
		if (!add_field(fields, count, ft_strdup("")))
			return (0);
	}
	return (free(parts), free(result), 1);
}

static void	remove_split_empty_tail(char **fields, int *count)
{
	if (*count > 0 && fields[*count - 1][0] == '\0')
	{
		free(fields[*count - 1]);
		fields[*count - 1] = NULL;
		(*count)--;
	}
}

int	parse_words_init(char ***fields, t_parse_words *pw_util, int *count)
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
	pw_util->split_tail = 0;
	pw_util->saw_quoted = 0;
	return (1);
}

static void	remove_empty_unquoted_word(char **fields, int *count,
		int saw_quoted)
{
	if (!saw_quoted && *count == 1 && fields[0][0] == '\0')
	{
		free(fields[0]);
		fields[0] = NULL;
		*count = 0;
	}
}

char	**parse_words(char *input, int *i, enum e_quotes *quotes,
		char **env)
{
	char			**fields;
	t_split_result	*result;
	char			*part;
	int				count;
	t_parse_words	pw_util;

	if (!parse_words_init(&fields, &pw_util, &count))
		return (NULL);
	while (input[*i] && !is_ws(input[*i]) && !is_operator(input[*i]))
	{
		if (input[*i] == '\'' || input[*i] == '\"')
		{
			part = parse_quoted_part(input, i, quotes, env);
			if (!part || !append_to_last(fields, count, part))
				return (NULL);
			pw_util.saw_quoted = 1;
			pw_util.split_tail = 0;
		}
		else
		{
			result = parse_plain_part(input, i, env);
			if (!result)
				return (NULL);
			pw_util.split_tail = result->trailing_ws;
			if (!merge_plain_parts(&fields, &count, result))
				return (NULL);
		}
	}
	if (pw_util.split_tail)
		remove_split_empty_tail(fields, &count);
	remove_empty_unquoted_word(fields, &count, pw_util.saw_quoted);
	return (fields);
}
