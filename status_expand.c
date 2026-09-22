/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status_expand.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 13:36:27 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/10 15:17:10 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*first_half(char *s, int end)
{
	char	*fh;
	int		i;

	i = 0;
	fh = malloc(end + 1);
	if (!fh)
		return (NULL);
	while (i < end)
	{
		fh[i] = s[i];
		i++;
	}
	fh[i] = '\0';
	return (fh);
}

char	*sec_half(char *s, int start)
{
	char	*sh;
	int		i;

	if (s[start] == '\0')
		return (NULL);
	sh = malloc((ft_strlen(s) - start) + 1);
	if (!sh)
		return (NULL);
	i = 0;
	while (s[start] != '\0')
		sh[i++] = s[start++];
	sh[i] = '\0';
	return (sh);
}

char	*stitch(char *fh, char *num, char *sh)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_strlen(fh) + ft_strlen(num) + ft_strlen(sh) + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0;
	while (fh != NULL && fh[j] != '\0')
		new[i++] = fh[j++];
	j = 0;
	while (num != NULL && num[j] != '\0')
		new[i++] = num[j++];
	j = 0;
	while (sh != NULL && sh[j] != '\0')
		new[i++] = sh[j++];
	new[i] = '\0';
	if (fh)
		free(fh);
	if (num)
		free(num);
	if (sh)
		free(sh);
	return (new);
}

static char	*make_new(char *s, int i, int status)
{
	char	*num;
	char	*new;
	char	*fh;
	char	*sh;

	num = ft_itoa(status);
	if (i == 0)
		fh = NULL;
	else
		fh = first_half(s, i);
	sh = sec_half(s, i + 2);
	new = stitch(fh, num, sh);
	return (new);
}

char	*status_expand(char *s, int status)
{
	char	*new;
	int		i;

	i = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0')
		{
			if (s[i] == '$' && s[i + 1] == '?'
				&& is_in_squotes(s, i, i + 1) == 0)
				break ;
			i++;
		}
		if (s[i] == '\0')
			return (s);
		new = make_new(s, i, status);
		free(s);
		s = new;
	}
	return (new);
}
