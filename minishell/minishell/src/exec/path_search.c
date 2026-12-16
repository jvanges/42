/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_search.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:42:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:42:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*join_path(const char *directory, const char *command)
{
	char	*tmp;
	char	*path;

	tmp = xstrjoin(directory, "/");
	path = xstrjoin(tmp, command);
	free(tmp);
	return (path);
}

static char	*search_paths(const char *command, char **paths)
{
	char	*candidate;
	char	*denied;
	size_t	i;

	denied = NULL;
	i = 0;
	while (paths[i])
	{
		candidate = join_path(paths[i], command);
		if (!access(candidate, F_OK) && !denied)
			denied = xstrdup(candidate);
		if (!access(candidate, X_OK))
		{
			free(denied);
			return (candidate);
		}
		free(candidate);
		i++;
	}
	return (denied);
}

char	*find_path(t_shell *shell, const char *command)
{
	char	**paths;
	char	*result;

	if (ft_strchr(command, '/'))
		return (xstrdup(command));
	if (!env_get(shell->env, "PATH"))
		return (NULL);
	paths = split_path(env_get(shell->env, "PATH"));
	if (!paths)
		return (NULL);
	result = search_paths(command, paths);
	free_array(paths);
	return (result);
}
