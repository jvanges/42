/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_wait.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:44:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:44:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	wait_heredoc(pid_t pid)
{
	int	status;
	int	result;

	result = waitpid(pid, &status, 0);
	while (result == -1 && errno == EINTR)
		result = waitpid(pid, &status, 0);
	if (result == -1)
		return (1);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		write(1, "\n", 1);
		g_signal = SIGINT;
		return (130);
	}
	return (signal_exit_status(status));
}

int	finish_heredoc(t_redir *redir, pid_t pid, int read_fd)
{
	int	status;

	setup_parent_signals();
	status = wait_heredoc(pid);
	setup_interactive_signals();
	if (status)
	{
		close(read_fd);
		return (status);
	}
	redir->fd = read_fd;
	return (0);
}
