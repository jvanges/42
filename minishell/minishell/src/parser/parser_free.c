/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_free.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:45:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:45:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	free_redirections(t_redir *redir)
{
	t_redir	*next;

	while (redir)
	{
		next = redir->next;
		free(redir->target);
		free(redir->expanded);
		if (redir->fd >= 0)
			close(redir->fd);
		free(redir);
		redir = next;
	}
}

void	free_commands(t_cmd *commands)
{
	t_cmd	*next;

	while (commands)
	{
		next = commands->next;
		ft_lstclear(&commands->words, free);
		free_array(commands->argv);
		free_redirections(commands->redirs);
		free(commands);
		commands = next;
	}
}
