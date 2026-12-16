/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:29:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:29:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	cd_path_error(const char *path)
{
	ft_putstr_fd("minishell: cd: ", 2);
	ft_putstr_fd((char *)path, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(strerror(errno), 2);
}

static char	*current_directory(t_shell *shell)
{
	char	*cwd;
	char	*pwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
		return (cwd);
	pwd = env_get(shell->env, "PWD");
	if (pwd)
		return (xstrdup(pwd));
	return (NULL);
}

static int	update_directories(t_shell *shell, char *oldpwd)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (oldpwd)
		env_set(shell, "OLDPWD", oldpwd, 1);
	if (cwd)
		env_set(shell, "PWD", cwd, 1);
	free(oldpwd);
	free(cwd);
	if (!cwd)
		return (1);
	return (0);
}

static char	*get_cd_path(t_shell *shell, char **argv)
{
	char	*path;

	if (array_len(argv) > 2)
	{
		error_message("cd", "too many arguments");
		return (NULL);
	}
	path = argv[1];
	if (!path)
	{
		path = env_get(shell->env, "HOME");
		if (!path)
			error_message("cd", "HOME not set");
	}
	return (path);
}

int	builtin_cd(t_shell *shell, char **argv)
{
	char	*path;
	char	*oldpwd;

	path = get_cd_path(shell, argv);
	if (!path)
		return (1);
	oldpwd = current_directory(shell);
	if (chdir(path) == -1)
	{
		free(oldpwd);
		cd_path_error(path);
		return (1);
	}
	return (update_directories(shell, oldpwd));
}
