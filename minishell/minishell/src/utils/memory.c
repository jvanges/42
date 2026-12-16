/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:12:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:12:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	*xmalloc(size_t size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	return (ptr);
}

char	*xstrdup(const char *str)
{
	char	*copy;

	copy = ft_strdup(str);
	if (!copy)
	{
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	return (copy);
}

char	*xstrjoin(const char *s1, const char *s2)
{
	char	*result;

	result = ft_strjoin(s1, s2);
	if (!result)
	{
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	return (result);
}
