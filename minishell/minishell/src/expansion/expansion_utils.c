/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:23:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:23:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	expand_redirection(t_shell *shell, t_cmd *cmd, t_redir *redir)
{
	char	**fields;

	if (redir->type == T_HEREDOC)
	{
		redir->expanded = strip_quotes(redir->target);
		return ;
	}
	fields = expand_word(shell, redir->target);
	if (array_len(fields) != 1)
	{
		error_message(redir->target, "ambiguous redirect");
		cmd->redir_error = 1;
		redir->error = 1;
		free_array(fields);
		return ;
	}
	redir->expanded = fields[0];
	free(fields);
}

int	expand_commands(t_shell *shell, t_cmd *commands)
{
	t_cmd	*cmd;
	t_list	*word;
	t_redir	*redir;

	cmd = commands;
	while (cmd)
	{
		word = cmd->words;
		while (word)
		{
			cmd->argv = append_arrays(cmd->argv,
					expand_word(shell, word->content));
			word = word->next;
		}
		redir = cmd->redirs;
		while (redir)
		{
			if (redir->type == T_HEREDOC || !cmd->redir_error)
				expand_redirection(shell, cmd, redir);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (1);
}
