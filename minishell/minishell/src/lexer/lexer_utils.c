/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:17:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:17:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_metachar(char c)
{
	return (is_space(c) || c == '|' || c == '<' || c == '>');
}

char	*read_word(const char *line, size_t *index)
{
	size_t	start;
	char	quote;

	start = *index;
	quote = 0;
	while (line[*index])
	{
		if (!quote && is_metachar(line[*index]))
			break ;
		if (!quote && (line[*index] == '\'' || line[*index] == '"'))
			quote = line[*index];
		else if (quote == line[*index])
			quote = 0;
		(*index)++;
	}
	if (quote)
	{
		error_message(NULL, "syntax error: unclosed quote");
		return (NULL);
	}
	return (ft_substr(line, start, *index - start));
}
