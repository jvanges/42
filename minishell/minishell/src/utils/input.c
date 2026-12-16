/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:41:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:41:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*read_stream_line(void)
{
	t_buffer	buffer;
	char		c;
	ssize_t		bytes;

	buffer_init(&buffer);
	bytes = read(STDIN_FILENO, &c, 1);
	while (bytes > 0)
	{
		if (c == '\n')
			break ;
		buffer_char(&buffer, c);
		bytes = read(STDIN_FILENO, &c, 1);
	}
	if (bytes <= 0 && !buffer.len)
	{
		free(buffer.data);
		return (NULL);
	}
	return (buffer_take(&buffer));
}

char	*read_input(int interactive)
{
	if (interactive)
		return (readline("minishell$ "));
	return (read_stream_line());
}

char	*read_heredoc_input(int interactive)
{
	if (interactive)
		return (readline("> "));
	return (read_stream_line());
}
