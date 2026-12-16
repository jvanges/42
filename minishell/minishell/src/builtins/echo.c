/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:28:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:28:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_echo_option(const char *arg)
{
	size_t	i;

	if (!arg || arg[0] != '-' || !arg[1])
		return (0);
	i = 1;
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

static int	echo_write(const char *str)
{
	ssize_t	written;
	size_t	len;

	len = ft_strlen(str);
	while (len)
	{
		written = write(STDOUT_FILENO, str, len);
		if (written <= 0)
		{
			error_command("echo", strerror(errno));
			return (0);
		}
		str += written;
		len -= written;
	}
	return (1);
}

int	builtin_echo(char **argv)
{
	size_t	i;
	int		newline;

	i = 1;
	newline = 1;
	while (is_echo_option(argv[i]))
	{
		newline = 0;
		i++;
	}
	while (argv[i])
	{
		if (!echo_write(argv[i]))
			return (1);
		if (argv[i + 1] && !echo_write(" "))
			return (1);
		i++;
	}
	if (newline && !echo_write("\n"))
		return (1);
	return (0);
}
