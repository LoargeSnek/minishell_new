/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 13:02:43 by anton             #+#    #+#             */
/*   Updated: 2026/09/26 11:52:21 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

static int	parse_words_init(char ***fields, t_parse_words *pw_util, int *count)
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

// Remove empty unquoted words
static void	reuw(char **fields, int *count,
		int saw_quoted)
{
	if (!saw_quoted && *count == 1 && fields[0][0] == '\0')
	{
		free(fields[0]);
		fields[0] = NULL;
		*count = 0;
	}
}

static int	fields_from_plain(t_parse_words *pw_util,
		t_fields_from_plain_words *ffpw, char ***fields, int *count)
{
	t_split_result	*result;

	result = parse_plain_part(ffpw->input, ffpw->i, ffpw->env, ffpw->hd_del);
	if (!result)
		return (0);
	pw_util->split_tail = result->trailing_ws;
	if (!merge_plain_parts(fields, count, result))
		return (0);
	return (1);
}

static t_fields_from_plain_words	new_ffwp(char *input, int *i,
		t_add_token add)
{
	t_fields_from_plain_words	ffwp;

	ffwp.input = input;
	ffwp.i = i;
	ffwp.env = add.env;
	ffwp.hd_del = add.hd_del;
	return (ffwp);
}

char	**parse_words(char *input, int *i, enum e_quotes *quotes,
			t_add_token add)
{
	char						**fields;
	char						*part;
	int							count;
	t_parse_words				pw_util;
	t_fields_from_plain_words	ffwp;

	if (!parse_words_init(&fields, &pw_util, &count))
		return (NULL);
	ffwp = new_ffwp(input, i, add);
	while (input[*i] && !is_ws(input[*i]) && !is_operator(input[*i]))
	{
		if (input[*i] == '\'' || input[*i] == '\"')
		{
			part = parse_quoted_part(input, i, quotes, add);
			if (!part || !append_to_last(fields, count, part))
				return (NULL);
			pw_util.saw_quoted = 1;
			pw_util.split_tail = 0;
		}
		else if (!fields_from_plain(&pw_util, &ffwp, &fields, &count))
			return (NULL);
	}
	if (pw_util.split_tail)
		remove_split_empty_tail(fields, &count);
	return (reuw(fields, &count, pw_util.saw_quoted), fields);
}
