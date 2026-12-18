/*
** rev_wstr_lisible.c
** Auteur : jvan-ges
** Version lisible de rev_wstr, avec une fonction dédiée à l'affichage.
*/

#include <unistd.h>

static int	is_blank(char c)
{
	return (c == ' ' || c == '\t');
}

static void	rev_wstr(char *str)
{
	int	i = 0;
	int	start;
	int	end;
	int	printed = 0;

	while (str[i])
		i++;
	while (i > 0)
	{
		while (i > 0 && is_blank(str[i - 1]))
			i--;
		if (i == 0)
			break ;
		end = i;
		while (i > 0 && !is_blank(str[i - 1]))
			i--;
		if (printed)
			write(1, " ", 1);
		start = i;
		while (start < end)
		{
			write(1, &str[start], 1);
			start++;
		}
		printed = 1;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rev_wstr(argv[1]);
	write(1, "\n", 1);
	return (0);
}
