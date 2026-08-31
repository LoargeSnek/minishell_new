/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/08/31 18:04:07 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"

t_data	*tokenizer_main(char *input, char **env)
{
	int		start;
	int		len;
	char	look_for;
	t_data	*head;

	len = 1;
	look_for = ' ';
	while(input[start])
	{
		if (input[start] == '\'')
			look_for = '\'';
		else if (input[start] == '\"')
			look_for = '\"';
		else if (input[start] == ' ')
		{
			start++;
			continue;
		}
		while (input[start + len] != look_for && input[start + len])
			len++;
		t_data_add_back(&head, ft_substr(input, start, len - 1));
	}
}

