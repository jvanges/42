/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:16:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:16:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*new_token(t_token_type type, char *value)
{
	t_token	*token;

	token = xmalloc(sizeof(t_token));
	token->type = type;
	token->value = value;
	token->next = NULL;
	return (token);
}

static void	add_token(t_token **tokens, t_token *token)
{
	t_token	*last;

	if (!*tokens)
	{
		*tokens = token;
		return ;
	}
	last = *tokens;
	while (last->next)
		last = last->next;
	last->next = token;
}

static t_token	*read_operator(const char *line, size_t *i)
{
	t_token_type	type;
	size_t			len;

	type = T_PIPE;
	len = 1;
	if (line[*i] == '<' && line[*i + 1] == '<')
		type = T_HEREDOC;
	else if (line[*i] == '>' && line[*i + 1] == '>')
		type = T_REDIR_APPEND;
	else if (line[*i] == '<')
		type = T_REDIR_IN;
	else if (line[*i] == '>')
		type = T_REDIR_OUT;
	if (type == T_HEREDOC || type == T_REDIR_APPEND)
		len = 2;
	*i += len;
	return (new_token(type, ft_substr(line, *i - len, len)));
}

t_token	*tokenize(const char *line)
{
	t_token	*tokens;
	t_token	*token;
	char	*word;
	size_t	i;

	tokens = NULL;
	i = 0;
	while (line[i])
	{
		while (is_space(line[i]))
			i++;
		if (!line[i])
			break ;
		if (line[i] == '|' || line[i] == '<' || line[i] == '>')
			token = read_operator(line, &i);
		else
		{
			word = read_word(line, &i);
			if (!word)
				return (free_tokens(tokens), NULL);
			token = new_token(T_WORD, word);
		}
		add_token(&tokens, token);
	}
	return (tokens);
}

void	free_tokens(t_token *tokens)
{
	t_token	*next;

	while (tokens)
	{
		next = tokens->next;
		free(tokens->value);
		free(tokens);
		tokens = next;
	}
}
