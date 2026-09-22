/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/15 11:19:21 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/15 11:19:23 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_hd	*last_del(t_hd *hds)
{
	while (hds->next != NULL)
		hds = hds->next;
	return (hds);
}

static char	*c_strjoin(char *s1, char *s2)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	while (s1 && s1[i])
	{
		new[i] = s1[i];
		i++;
	}
	while (s2 && s2[j])
		new[i++] = s2[j++];
	new[i] = '\0';
	if (s1)
		free(s1);
	if (s2)
		free(s2);
	return (new);
}

static t_hd	*make_node(int i, t_data *data, int squotes, char **envp)
{
	t_hd	*new;
	char	*num;

	num = ft_itoa(i);
	new = malloc(sizeof(t_hd));
	if (!new)
		return (NULL);
	new->name = ft_strdup(".heredoc");
	new->name = c_strjoin(new->name, num);
	new->name = c_strjoin(new->name, ft_strdup(".tmp"));
	new->fd = open(new->name, O_RDWR | O_CREAT, 0777);
	new->read = 0;
	new->next = NULL;
	new->eof = ft_strdup(data->str);
	if (!squotes)
		new->eof = expand(new->eof, envp);
	return (new);
}

static void	add_back(t_hd **head, t_hd *new)
{
	t_hd	*r;

	if (*head == NULL)
	{
		*head = new;
		return ;
	}
	if (new == NULL)
		return ;
	r = *head;
	while (r->next != NULL)
		r = r->next;
	r->next = new;
}

t_hd	*create_heredocs(t_data *data, int squotes, char **envp)
{
	t_hd	*head;
	t_hd	*new;
	int		i;

	i = 0;
	data = get_next_del(data);
	head = make_node(i, data, squotes, envp);
	i++;
	data = get_next_del(data);
	while (data != NULL)
	{
		new = make_node(i, data, squotes, envp);
		add_back(&head, new);
		i++;
		data = get_next_del(data);
	}
	return (head);
}
