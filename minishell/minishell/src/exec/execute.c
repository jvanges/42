/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:39:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:39:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	restore_standard(int saved_in, int saved_out)
{
	if (saved_in >= 0)
	{
		dup2(saved_in, STDIN_FILENO);
		close(saved_in);
	}
	if (saved_out >= 0)
	{
		dup2(saved_out, STDOUT_FILENO);
		close(saved_out);
	}
}

static int	execute_parent(t_shell *shell, t_cmd *cmd)
{
	int	saved_in;
	int	saved_out;
	int	status;

	saved_in = dup(STDIN_FILENO);
	saved_out = dup(STDOUT_FILENO);
	if (saved_in == -1 || saved_out == -1)
	{
		restore_standard(saved_in, saved_out);
		error_command("dup", strerror(errno));
		return (1);
	}
	status = apply_redirections(cmd);
	if (!status && cmd->argv && cmd->argv[0])
		status = run_builtin(shell, cmd->argv);
	restore_standard(saved_in, saved_out);
	return (status);
}

int	execute_commands(t_shell *shell, t_cmd *commands)
{
	int	status;

	expand_commands(shell, commands);
	status = prepare_heredocs(shell, commands);
	if (status)
		return (status);
	if (!commands->next && (!commands->argv || !commands->argv[0]
			|| is_builtin(commands->argv[0])))
		return (execute_parent(shell, commands));
	return (launch_pipeline(shell, commands));
}
