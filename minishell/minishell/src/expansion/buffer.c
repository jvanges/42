/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buffer.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:20:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:20:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	buffer_init(t_buffer *buffer)
{
	buffer->data = NULL;
	buffer->len = 0;
	buffer->cap = 0;
}

void	buffer_char(t_buffer *buffer, char c)
{
	char	*new_data;
	size_t	new_cap;

	if (buffer->len + 2 > buffer->cap)
	{
		new_cap = 16;
		if (buffer->cap)
			new_cap = buffer->cap * 2;
		new_data = xmalloc(new_cap);
		if (buffer->data)
			ft_memcpy(new_data, buffer->data, buffer->len);
		free(buffer->data);
		buffer->data = new_data;
		buffer->cap = new_cap;
	}
	buffer->data[buffer->len++] = c;
	buffer->data[buffer->len] = '\0';
}

void	buffer_string(t_buffer *buffer, const char *str)
{
	while (str && *str)
	{
		buffer_char(buffer, *str);
		str++;
	}
}

char	*buffer_take(t_buffer *buffer)
{
	char	*result;

	if (!buffer->data)
		return (xstrdup(""));
	result = buffer->data;
	buffer->data = NULL;
	buffer->len = 0;
	buffer->cap = 0;
	return (result);
}
