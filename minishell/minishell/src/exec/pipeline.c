/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:40:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:40:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_process(t_shell *shell, t_cmd *cmd, int input, int fds[2])
{
	setup_child_signals();
	shell->interactive = 0;
	if (input != -1)
		dup2(input, STDIN_FILENO);
	if (cmd->next)
		dup2(fds[1], STDOUT_FILENO);
	if (input != -1)
		close(input);
	if (cmd->next)
	{
		close(fds[0]);
		close(fds[1]);
	}
	if (apply_redirections(cmd))
		exit(1);
	if (!cmd->argv || !cmd->argv[0])
		exit(0);
	if (is_builtin(cmd->argv[0]))
		exit(run_builtin(shell, cmd->argv));
	exec_external(shell, cmd->argv);
}

static pid_t	fork_error(t_cmd *cmd, int fds[2])
{
	if (cmd->next)
	{
		close(fds[0]);
		close(fds[1]);
	}
	error_command("fork", strerror(errno));
	return (-1);
}

static void	parent_fds(t_cmd *cmd, int fds[2], int *input)
{
	if (*input != -1)
		close(*input);
	*input = -1;
	if (cmd->next)
	{
		close(fds[1]);
		*input = fds[0];
	}
}

static pid_t	fork_command(t_shell *shell, t_cmd *cmd, int *input, int *count)
{
	int		fds[2];
	pid_t	pid;

	if (cmd->next && pipe(fds) == -1)
		return (error_command("pipe", strerror(errno)), -1);
	pid = fork();
	if (pid == 0)
		child_process(shell, cmd, *input, fds);
	if (pid == -1)
		return (fork_error(cmd, fds));
	parent_fds(cmd, fds, input);
	(*count)++;
	return (pid);
}

int	launch_pipeline(t_shell *shell, t_cmd *commands)
{
	int		input;
	int		count;
	pid_t	pid;
	pid_t	last_pid;

	input = -1;
	count = 0;
	last_pid = -1;
	setup_parent_signals();
	while (commands)
	{
		pid = fork_command(shell, commands, &input, &count);
		if (pid == -1)
			break ;
		last_pid = pid;
		commands = commands->next;
	}
	if (input != -1)
		close(input);
	setup_interactive_signals();
	return (wait_children(count, last_pid));
}
