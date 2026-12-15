/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_test.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 18:00:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/10/28 18:00:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "../get_next_line.h"

static void	print_result(char *line, int i)
{
	printf("ligne %02d -> [%s]", i, line);
	if (line[ft_strlen(line) - 1] != '\n')
		printf("(EOF sans \\n)");
	printf("\n");
}

/* Test de la partie obligatoire : lit un fichier (ou stdin) ligne par
** ligne et affiche chaque ligne encadree de marqueurs. */
int	main(int argc, char **argv)
{
	int		fd;
	char	*line;
	int		i;

	fd = 0;
	if (argc > 1)
		fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (perror("open"), 1);
	i = 1;
	line = get_next_line(fd);
	while (line)
	{
		print_result(line, i++);
		free(line);
		line = get_next_line(fd);
	}
	printf("fin -> NULL\n");
	if (argc > 1)
		close(fd);
	return (0);
}
