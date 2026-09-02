/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/31 14:17:09 by anton             #+#    #+#             */
/*   Updated: 2026/09/02 14:00:14 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ms_parsing.h"

enum e_type builtin_or_pipe(char *str, enum e_type *token_type)
{

}

char *search_in_path(char *str, char **env)
{
	char	*path;
	char	*full_path;
	int		i;
	int		path_len;
	int		str_len;

	i = 0;
	while (env[i] && ft_strncmp(env[i], "PATH=", 5) != 0)
		i++;
	if (!env[i])
		return (NULL);
	path = env[i] + 5;
	str_len = ft_strlen(str);
	while (*path)
	{
		path_len = 0;
		while (path[path_len] && path[path_len] != ':')
			path_len++;
		full_path = malloc(path_len + str_len + 2);
		if (!full_path)
			return (NULL);
		ft_strlcpy(full_path, path, path_len + 1);
		full_path[path_len] = '/';
		ft_strlcpy(full_path + path_len + 1, str, str_len + 1);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		path += path_len;
		if (*path == ':')
			path++;
	}
	return (NULL);
}

t_data	*t_data_new(char *str, enum e_quotes quotes, enum e_type *token_type, char **env)
{
	t_data	*new;

	if (!str)
		return (NULL);
	new = (t_data *)malloc(sizeof(t_data));
	if (!new)
		return (NULL);
	new->quotes = quotes;
	new->str = str;
	*token_type = builtin_or_pipe(str, token_type);
	if (*token_type == CMD)
	{
		new->cmd_path = search_in_path(str, env);
		if (!new->cmd_path)
			*token_type = ARG;
	}
	new->type = *token_type;
	new->next = new;
	new->prev = new;
	return (new);
}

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
