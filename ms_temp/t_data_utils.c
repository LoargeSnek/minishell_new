/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   t_data_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 12:58:42 by anton             #+#    #+#             */
/*   Updated: 2026/09/07 13:56:44 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_parsing.h"
#include <unistd.h>
#include <stdlib.h>

// Parameters: head is the list address and new is the token to append.
// Used to append a token to the doubly linked list.
void	t_data_add_back(t_data **head, t_data *create)
{
	t_data	*last;

	if (!head || !create)
		return ;
	create->next = NULL;
	if (!*head)
	{
		create->prev = NULL;
		*head = create;
		return ;
	}
	last = *head;
	while (last->next)
		last = last->next;
	last->next = create;
	create->prev = last;
}

// Parameters: str is token text, quotes is its quote state,
// token_type is its type, and env is used for PATH lookup.
// Returns: a new token, or NULL on allocation failure.
// Used to initialize every word and operator token.
t_data	*t_data_new(char *str, enum e_quotes quotes,
		enum e_type token_type, char **env)
{
	t_data	*new;

	if (!str)
		return (NULL);
	new = malloc(sizeof(t_data));
	if (!new)
	{
		free(str);
		return (NULL);
	}
	new->str = str;
	new->quotes = quotes;
	new->type = token_type;
	new->cmd_path = NULL;
	if (token_type == CMD)
	{
		new->cmd_path = search_in_path(str, env);
		if (!new->cmd_path)
			new->type = ARG;
	}
	new->next = NULL;
	new->prev = NULL;
	return (new);
}
