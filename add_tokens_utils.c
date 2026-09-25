/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_tokens_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/22 09:39:23 by anton             #+#    #+#             */
/*   Updated: 2026/09/25 14:56:37 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"
#include <unistd.h>

int	add_operator_token(t_data **head, char *input,
		t_add_token *add_token)
{
	t_data		*new;
	char		*str;
	enum e_type	type;
	int			len;

	len = operator_len(input + add_token->i);
	type = operator_type(input + add_token->i);
	str = ft_substr(input, add_token->i, len);
	new = t_data_new(str, NOQUOTES, type, add_token->env);
	if (!new)
		return (0);
	t_data_add_back(head, new);
	add_token->i += len;
	if (type == PIPE)
		add_token->type = CMD;
	else
		add_token->type = ARG;
	return (1);
}

static void	free_word_fields(char **fields, int start)
{
	while (fields[start])
	{
		free(fields[start]);
		start++;
	}
	free(fields);
}

int	add_word_tokens(t_data **head, char *input, t_add_token *add)
{
	char			**fields;
	t_data			*new;
	enum e_quotes	quotes;
	int				field;

	quotes = NOQUOTES;
	fields = parse_words(input, &add->i, &quotes, add->env, add->hd_del);
	if (!fields)
		return (0);
	field = -1;
	while (field++, fields[field])
	{
		new = t_data_new(fields[field], quotes, add->type, add->env);
		if (!new)
			return (free_word_fields(fields, field + 1), 0);
		fields[field] = NULL;
		t_data_add_back(head, new);
		if (field == 0 && add->type == CMD)
		{
			if (is_builtin(new->str))
				new->type = BUILTIN;
			add->type = ARG;
		}
	}
	return (free(fields), 1);
}
