/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_words_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/22 12:36:22 by asadik            #+#    #+#             */
/*   Updated: 2026/09/22 12:40:36 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

int	append_to_last(char **fields, int count, char *part)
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

static int	parts_into_fields(char ***fields, int *count, char **parts, int *i)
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

int	merge_plain_parts(char ***fields, int *count,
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

void	remove_split_empty_tail(char **fields, int *count)
{
	if (*count > 0 && fields[*count - 1][0] == '\0')
	{
		free(fields[*count - 1]);
		fields[*count - 1] = NULL;
		(*count)--;
	}
}
