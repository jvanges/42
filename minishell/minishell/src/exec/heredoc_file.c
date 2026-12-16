/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:47:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:47:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	pointer_hex(unsigned long value, char output[17])
{
	const char	*digits;
	int			i;

	digits = "0123456789abcdef";
	output[16] = '\0';
	i = 15;
	while (i >= 0)
	{
		output[i] = digits[value % 16];
		value /= 16;
		i--;
	}
}

static char	*heredoc_filename(t_redir *redir)
{
	char	hex[17];
	char	*pid;
	char	*base;
	char	*prefix;
	char	*path;

	pointer_hex((unsigned long)redir, hex);
	pid = ft_itoa(getpid());
	base = xstrjoin("/tmp/minishell-heredoc-", pid);
	free(pid);
	prefix = xstrjoin(base, "-");
	free(base);
	path = xstrjoin(prefix, hex);
	free(prefix);
	return (path);
}

int	open_heredoc_files(t_redir *redir, int fds[2])
{
	char	*path;

	path = heredoc_filename(redir);
	fds[1] = open(path, O_RDWR | O_CREAT | O_EXCL, 0600);
	if (fds[1] == -1)
	{
		error_command("here-document", strerror(errno));
		free(path);
		return (1);
	}
	fds[0] = open(path, O_RDONLY);
	unlink(path);
	free(path);
	if (fds[0] == -1)
	{
		close(fds[1]);
		error_command("here-document", strerror(errno));
		return (1);
	}
	return (0);
}
