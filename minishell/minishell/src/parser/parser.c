/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:18:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:18:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_empty(t_cmd *cmd)
{
	return (!cmd->words && !cmd->redirs);
}

static t_cmd	*syntax_failure(t_cmd *commands, const char *token)
{
	error_syntax(token);
	free_commands(commands);
	return (NULL);
}

static int	parse_redirection(t_cmd *cmd, t_token *token)
{
	if (!token->next)
	{
		error_syntax("newline");
		return (0);
	}
	if (token->next->type != T_WORD)
	{
		error_syntax(token->next->value);
		return (0);
	}
	add_redirection(cmd, token->type, token->next->value);
	return (1);
}

static t_token	*parse_step(t_cmd *commands, t_cmd **current,
		t_token *tokens, int *error)
{
	if (tokens->type == T_PIPE)
	{
		if (is_empty(*current))
		{
			syntax_failure(commands, "|");
			*error = 1;
			return (NULL);
		}
		*current = new_command();
		add_command(&commands, *current);
		return (tokens->next);
	}
	if (tokens->type != T_WORD)
	{
		if (!parse_redirection(*current, tokens))
		{
			free_commands(commands);
			*error = 1;
			return (NULL);
		}
		return (tokens->next->next);
	}
	add_word(*current, tokens->value);
	return (tokens->next);
}

t_cmd	*parse_tokens(t_token *tokens)
{
	t_cmd	*commands;
	t_cmd	*current;
	int		error;

	if (!tokens)
		return (NULL);
	commands = new_command();
	current = commands;
	error = 0;
	while (tokens)
		tokens = parse_step(commands, &current, tokens, &error);
	if (error)
		return (NULL);
	if (is_empty(current))
		return (syntax_failure(commands, "newline"));
	return (commands);
}
