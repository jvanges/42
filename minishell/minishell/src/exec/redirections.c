/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:37:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:37:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	open_redirection(t_redir *redir)
{
	if (redir->type == T_REDIR_IN)
		return (open(redir->expanded, O_RDONLY));
	if (redir->type == T_REDIR_OUT)
		return (open(redir->expanded, O_WRONLY | O_CREAT | O_TRUNC, 0644));
	if (redir->type == T_REDIR_APPEND)
		return (open(redir->expanded, O_WRONLY | O_CREAT | O_APPEND, 0644));
	return (redir->fd);
}

static int	redirection_error(t_redir *redir)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(redir->expanded, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(strerror(errno), 2);
	return (1);
}

static int	redirect_fd(t_redir *redir, int target)
{
	int	fd;

	fd = open_redirection(redir);
	if (fd == -1)
		return (redirection_error(redir));
	if (dup2(fd, target) == -1)
	{
		close(fd);
		return (redirection_error(redir));
	}
	if (fd != target)
		close(fd);
	if (redir->type == T_HEREDOC)
		redir->fd = -1;
	return (0);
}

int	apply_redirections(t_cmd *cmd)
{
	t_redir	*redir;
	int		target;

	if (cmd->redir_error)
		return (1);
	redir = cmd->redirs;
	while (redir)
	{
		if (redir->type == T_REDIR_IN || redir->type == T_HEREDOC)
			target = STDIN_FILENO;
		else
			target = STDOUT_FILENO;
		if (redirect_fd(redir, target))
			return (1);
		redir = redir->next;
	}
	return (0);
}
