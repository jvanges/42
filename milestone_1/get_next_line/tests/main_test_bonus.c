/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_test_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 18:00:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/10/28 18:00:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "../get_next_line_bonus.h"

static void	print_fd_line(int fd, char *line)
{
	if (!line)
		return ;
	printf("fd%d: [%s]", fd, line);
	if (line[ft_strlen(line) - 1] != '\n')
		printf("\n");
}

/* Test du bonus : lit en alternance sur deux fichiers ouverts pour
** verifier que chaque fd conserve son etat de lecture. */
int	main(int argc, char **argv)
{
	int		fd1;
	int		fd2;
	char	*l1;
	char	*l2;

	if (argc != 3)
		return (printf("usage: %s file1 file2\n", argv[0]), 1);
	fd1 = open(argv[1], O_RDONLY);
	fd2 = open(argv[2], O_RDONLY);
	if (fd1 < 0 || fd2 < 0)
		return (perror("open"), 1);
	l1 = get_next_line(fd1);
	l2 = get_next_line(fd2);
	while (l1 || l2)
	{
		print_fd_line(fd1, l1);
		print_fd_line(fd2, l2);
		free(l1);
		free(l2);
		l1 = get_next_line(fd1);
		l2 = get_next_line(fd2);
	}
	return (close(fd1), close(fd2), 0);
}
