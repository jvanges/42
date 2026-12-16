/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:27:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:27:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(const char *name)
{
	if (!name)
		return (0);
	return (!ft_strncmp(name, "echo", 5) || !ft_strncmp(name, "cd", 3)
		|| !ft_strncmp(name, "pwd", 4) || !ft_strncmp(name, "export", 7)
		|| !ft_strncmp(name, "unset", 6) || !ft_strncmp(name, "env", 4)
		|| !ft_strncmp(name, "exit", 5));
}

int	run_builtin(t_shell *shell, char **argv)
{
	if (!ft_strncmp(argv[0], "echo", 5))
		return (builtin_echo(argv));
	if (!ft_strncmp(argv[0], "cd", 3))
		return (builtin_cd(shell, argv));
	if (!ft_strncmp(argv[0], "pwd", 4))
		return (builtin_pwd());
	if (!ft_strncmp(argv[0], "export", 7))
		return (builtin_export(shell, argv));
	if (!ft_strncmp(argv[0], "unset", 6))
		return (builtin_unset(shell, argv));
	if (!ft_strncmp(argv[0], "env", 4))
		return (builtin_env(shell, argv));
	return (builtin_exit(shell, argv));
}
