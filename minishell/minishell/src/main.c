/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:35:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:35:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

static int	blank_line(const char *line)
{
	while (*line)
	{
		if (!is_space(*line))
			return (0);
		line++;
	}
	return (1);
}

static void	process_line(t_shell *shell, char *line)
{
	t_token	*tokens;
	t_cmd	*commands;

	tokens = tokenize(line);
	if (!tokens)
	{
		if (!blank_line(line))
			shell->last_status = 2;
		return ;
	}
	commands = parse_tokens(tokens);
	free_tokens(tokens);
	if (!commands)
	{
		shell->last_status = 2;
		return ;
	}
	shell->last_status = execute_commands(shell, commands);
	free_commands(commands);
}

static void	shell_loop(t_shell *shell)
{
	char	*line;

	while (1)
	{
		if (g_signal == SIGINT)
		{
			shell->last_status = 130;
			g_signal = 0;
		}
		line = read_input(shell->interactive);
		if (!line)
			break ;
		if (g_signal == SIGINT)
			shell->last_status = 130;
		if (shell->interactive && *line)
			add_history(line);
		process_line(shell, line);
		free(line);
		if (shell->must_exit)
			break ;
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	shell.env = env_init(envp);
	shell.last_status = 0;
	shell.interactive = isatty(STDIN_FILENO);
	shell.must_exit = 0;
	setup_interactive_signals();
	shell_loop(&shell);
	if (shell.interactive && !shell.must_exit)
		ft_putendl_fd("exit", 1);
	rl_clear_history();
	free_env(shell.env);
	return (shell.last_status);
}
