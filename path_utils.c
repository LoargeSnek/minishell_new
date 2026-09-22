/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 12:54:29 by anton             #+#    #+#             */
/*   Updated: 2026/09/21 13:51:04 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

static char	*join_path(char *dir, int dir_len, char *name)
{
	char	*path;
	int		name_len;
	int		slash;

	name_len = ft_strlen(name);
	slash = dir_len > 0;
	path = malloc(dir_len + slash + name_len + 1);
	if (!path)
		return (NULL);
	if (dir_len)
		ft_memcpy(path, dir, dir_len);
	if (slash)
		path[dir_len] = '/';
	ft_memcpy(path + dir_len + slash, name, name_len);
	path[dir_len + slash + name_len] = '\0';
	return (path);
}

static char	*get_path(char **env)
{
	int		i;
	// char	*default_path;

	// default_path = "/usr/local/bin:/usr/bin:/bin";
	// if (!env)
	// 	return (default_path);
	i = 0;
	while (env[i] && ft_strncmp(env[i], "PATH=", 5) != 0)
		i++;
	if (!env[i])
		return (NULL); // not default_path
	return (env[i] + 5);
}

static char	*search_path_entries(char *path, char *name)
{
	char		*full_path;
	int			start;
	int			end;
	struct stat	stat_buf;

	start = 0;
	while (1)
	{
		end = start;
		while (path[end] && path[end] != ':')
			end++;
		full_path = join_path(path + start, end - start, name);
		if (!full_path)
			return (NULL);
		if (access(full_path, X_OK) == 0 && stat(full_path, &stat_buf)
			== 0 && (stat_buf.st_mode & S_IFDIR) == 0)
			return (full_path);
		free(full_path);
		if (!path[end])
			break ;
		start = end + 1;
	}
	return (NULL);
}

char	*search_in_path(char *str, char **env)
{
	char		*path;

	if (!str || !env)
		return (NULL);
	if (ft_strchr(str, '/'))
		return (ft_strdup(str));
	path = get_path(env);
	if (!path)
		return (NULL);
	return (search_path_entries(path, str));
}
