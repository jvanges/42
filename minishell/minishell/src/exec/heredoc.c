/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:36:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:36:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	heredoc_eof(const char *delimiter)
{
	ft_putstr_fd("minishell: warning: here-document ", 2);
	ft_putstr_fd("delimited by end-of-file (wanted `", 2);
	ft_putstr_fd((char *)delimiter, 2);
	ft_putendl_fd("')", 2);
}

static void	heredoc_child(t_shell *shell, t_redir *redir, int write_fd)
{
	char	*line;
	char	*expanded;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		line = read_heredoc_input(shell->interactive);
		if (!line || !ft_strncmp(line, redir->expanded,
				ft_strlen(redir->expanded) + 1))
			break ;
		if (has_quotes(redir->target))
			expanded = xstrdup(line);
		else
			expanded = expand_heredoc(shell, line);
		write(write_fd, expanded, ft_strlen(expanded));
		write(write_fd, "\n", 1);
		free(expanded);
		free(line);
	}
	free(line);
	if (!line)
		heredoc_eof(redir->expanded);
	close(write_fd);
	exit(0);
}

static int	open_heredoc(t_shell *shell, t_redir *redir)
{
	int		fds[2];
	pid_t	pid;

	if (open_heredoc_files(redir, fds))
		return (1);
	pid = fork();
	if (pid == -1)
	{
		close(fds[0]);
		close(fds[1]);
		return (error_command("fork", strerror(errno)), 1);
	}
	if (pid == 0)
	{
		close(fds[0]);
		heredoc_child(shell, redir, fds[1]);
	}
	close(fds[1]);
	return (finish_heredoc(redir, pid, fds[0]));
}

int	prepare_heredocs(t_shell *shell, t_cmd *commands)
{
	t_redir	*redir;
	int		status;

	while (commands)
	{
		redir = commands->redirs;
		while (redir)
		{
			if (redir->type == T_HEREDOC)
			{
				status = open_heredoc(shell, redir);
				if (status)
					return (status);
			}
			redir = redir->next;
		}
		commands = commands->next;
	}
	return (0);
}
