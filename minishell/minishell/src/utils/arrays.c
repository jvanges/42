/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arrays.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:13:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:13:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_array(char **array)
{
	size_t	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

size_t	array_len(char **array)
{
	size_t	len;

	len = 0;
	while (array && array[len])
		len++;
	return (len);
}

char	**list_to_array(t_list *list)
{
	char	**array;
	t_list	*next;
	size_t	i;

	array = xmalloc(sizeof(char *) * (ft_lstsize(list) + 1));
	i = 0;
	while (list)
	{
		next = list->next;
		array[i] = list->content;
		free(list);
		list = next;
		i++;
	}
	array[i] = NULL;
	return (array);
}

char	**append_arrays(char **first, char **second)
{
	char	**result;
	size_t	i;
	size_t	j;

	result = xmalloc(sizeof(char *) * (array_len(first)
				+ array_len(second) + 1));
	i = 0;
	j = 0;
	while (first && first[i])
	{
		result[j++] = first[i++];
	}
	i = 0;
	while (second && second[i])
	{
		result[j++] = second[i++];
	}
	result[j] = NULL;
	free(first);
	free(second);
	return (result);
}
