/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_split.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:46:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:46:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*path_part(const char *path, size_t start, size_t len)
{
	if (!len)
		return (xstrdup("."));
	return (ft_substr(path, start, len));
}

static size_t	path_count(const char *path)
{
	size_t	count;

	count = 1;
	while (*path)
	{
		if (*path == ':')
			count++;
		path++;
	}
	return (count);
}

char	**split_path(const char *path)
{
	char	**parts;
	size_t	count;
	size_t	i;
	size_t	start;

	parts = xmalloc(sizeof(char *) * (path_count(path) + 1));
	count = 0;
	start = 0;
	i = 0;
	while (1)
	{
		if (path[i] == ':' || !path[i])
		{
			parts[count++] = path_part(path, start, i - start);
			if (!path[i])
				break ;
			start = i + 1;
		}
		i++;
	}
	parts[count] = NULL;
	return (parts);
}
