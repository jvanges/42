/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:38:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:38:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_error(const char *command, int error)
{
	if ((ft_strchr(command, '/') && (error == ENOENT || error == ENOTDIR)))
		error_command(command, strerror(error));
	else if (error == ENOENT || error == ENOTDIR)
		error_command(command, "command not found");
	else
		error_command(command, strerror(error));
	if (error == ENOENT || error == ENOTDIR)
		exit(127);
	exit(126);
}

static void	check_directory(char *path, const char *command)
{
	struct stat	info;

	if (!stat(path, &info) && S_ISDIR(info.st_mode))
	{
		free(path);
		error_command(command, "Is a directory");
		exit(126);
	}
}

static int	execute_script(char *path, char **argv, char **envp)
{
	char	**script_argv;
	size_t	i;

	script_argv = xmalloc(sizeof(char *) * (array_len(argv) + 2));
	script_argv[0] = (char *)"/bin/sh";
	script_argv[1] = path;
	i = 1;
	while (argv[i])
	{
		script_argv[i + 1] = argv[i];
		i++;
	}
	script_argv[i + 1] = NULL;
	execve("/bin/sh", script_argv, envp);
	i = errno;
	free(script_argv);
	return (i);
}

void	exec_external(t_shell *shell, char **argv)
{
	char	*path;
	char	**envp;
	int		error;

	if (!argv[0][0])
		exec_error(argv[0], ENOENT);
	path = find_path(shell, argv[0]);
	if (!path)
		exec_error(argv[0], ENOENT);
	check_directory(path, argv[0]);
	envp = env_to_array(shell->env);
	execve(path, argv, envp);
	error = errno;
	if (error == ENOEXEC)
		error = execute_script(path, argv, envp);
	free(path);
	free_array(envp);
	exec_error(argv[0], error);
}
