/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 12:54:29 by anton             #+#    #+#             */
/*   Updated: 2026/09/14 05:20:52 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

// Parameters: dir is a PATH entry, dir_len its length, and name the command.
// Returns: a newly allocated path, or NULL on allocation failure.
// Used to combine one PATH directory with a command name.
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

// Parameters: env is the environment array.
// Returns: the PATH value, or NULL if PATH is absent.
// Used before searching for a command in PATH.
static char	*get_path(char **env)
{
	int	i;

	if (!env)
		return (NULL);
	i = 0;
	while (env[i] && ft_strncmp(env[i], "PATH=", 5) != 0)
		i++;
	if (!env[i])
		return (NULL);
	return (env[i] + 5);
}

// Parameters: path is PATH's value and name is the command name.
// Returns: an executable path, or NULL if none is found.
// Used to test every directory in PATH.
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
			return (ft_strdup(full_path));
		free(full_path);
		if (!path[end])
			break ;
		start = end + 1;
	}
	return (NULL);
}

// Parameters: str is a command name or explicit path, env is the environment.
// Returns: an executable path, or NULL if it cannot be found.
// Used when initializing the cmd_path field of a command token.
char	*search_in_path(char *str, char **env)
{
	char		*path;
	struct stat	stat_buf;

	if (!str || !env)
		return (NULL);
	if (ft_strchr(str, '/'))
	{
		if (access(str, X_OK) == 0 && stat(str, &stat_buf)
			== 0 && (stat_buf.st_mode & S_IFDIR) == 0)
			return (ft_strdup(str));
		return (NULL);
	}
	path = get_path(env);
	if (!path)
		return (NULL);
	return (search_path_entries(path, str));
}
