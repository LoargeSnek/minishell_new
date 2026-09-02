/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/02 10:46:36 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"

t_data	*tokenizer_main(char *input, char **env)
{
	int				start;
	int				len;
	char			look_for;
	t_data			*head;
	enum e_quotes	quotes;
	enum e_type		token_type;

	len = 0;
	look_for = ' ';
	quotes = NOQUOTES;
	token_type = CMD;
	while(input[start])
	{
		if (input[start] == '\'')
		{
			look_for = '\'';
			quotes = SQUOTES;
			start++;
		}
		else if (input[start] == '\"')
		{	
			look_for = '\"';
			quotes = DQUOTES;
			start++;
		}
		else if (input[start] == ' ')
		{
			start++;
			continue;
		}
		while (input[start + len] != look_for && input[start + len])
			len++;
		t_data_add_back(&head,
			t_data_new(ft_substr(input, start, len - 1), quotes, &token_type, env));
		start = start + len + 1;
		len = 0;
		look_for = ' ';
		quotes = NOQUOTES;
	}
	return(head);
}

