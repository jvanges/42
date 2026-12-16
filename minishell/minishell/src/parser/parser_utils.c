/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:19:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:19:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*new_command(void)
{
	t_cmd	*cmd;

	cmd = xmalloc(sizeof(t_cmd));
	cmd->words = NULL;
	cmd->argv = NULL;
	cmd->redirs = NULL;
	cmd->redir_error = 0;
	cmd->next = NULL;
	return (cmd);
}

void	add_command(t_cmd **commands, t_cmd *cmd)
{
	t_cmd	*last;

	if (!*commands)
	{
		*commands = cmd;
		return ;
	}
	last = *commands;
	while (last->next)
		last = last->next;
	last->next = cmd;
}

void	add_word(t_cmd *cmd, const char *word)
{
	t_list	*node;
	char	*copy;

	copy = xstrdup(word);
	node = ft_lstnew(copy);
	if (!node)
	{
		free(copy);
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	ft_lstadd_back(&cmd->words, node);
}

void	add_redirection(t_cmd *cmd, t_token_type type, const char *target)
{
	t_redir	*redir;
	t_redir	*last;

	redir = xmalloc(sizeof(t_redir));
	redir->type = type;
	redir->target = xstrdup(target);
	redir->expanded = NULL;
	redir->fd = -1;
	redir->error = 0;
	redir->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = redir;
	else
	{
		last = cmd->redirs;
		while (last->next)
			last = last->next;
		last->next = redir;
	}
}
