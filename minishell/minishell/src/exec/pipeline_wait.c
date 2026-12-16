/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_wait.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:43:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:43:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_signal(int signaled)
{
	if (signaled == SIGINT)
		write(1, "\n", 1);
	else if (signaled == SIGQUIT)
		ft_putendl_fd("Quit (core dumped)", 2);
}

int	wait_children(int count, pid_t last_pid)
{
	int		status;
	int		last_status;
	int		signaled;
	pid_t	pid;
	int		i;

	last_status = 1;
	signaled = 0;
	i = 0;
	while (i < count)
	{
		pid = wait(&status);
		if (pid == -1 && errno == EINTR)
			continue ;
		if (pid == -1)
			break ;
		if (pid == last_pid)
			last_status = signal_exit_status(status);
		if (WIFSIGNALED(status))
			signaled = WTERMSIG(status);
		i++;
	}
	print_signal(signaled);
	return (last_status);
}
