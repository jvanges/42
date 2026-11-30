/*
** rostring.c
** Auteur : jvan-ges
** Affiche la chaîne pivotée d'un mot vers la gauche (le 1er mot passe en dernier).
*/

#include <unistd.h>

/*
** Algorithme : on isole le premier mot (entre start et i), puis on
** affiche tous les mots suivants séparés par UN seul espace, puis le
** premier mot à la fin. Les espaces/tabulations en trop sont ignorés.
*/
static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static int	print_rest(char *str, int i)
{
	int	printed = 0;

	while (str[i])
	{
		while (str[i] && is_space(str[i]))
			i++;
		if (!str[i])
			break ;
		if (printed)
			write(1, " ", 1);
		while (str[i] && !is_space(str[i]))
		{
			write(1, &str[i], 1);
			i++;
		}
		printed = 1;
	}
	return (printed);
}

int	main(int argc, char **argv)
{
	int	i = 0;
	int	start;

	if (argc >= 2)
	{
		while (is_space(argv[1][i]))
			i++;
		start = i;
		while (argv[1][i] && !is_space(argv[1][i]))
			i++;
		if (print_rest(argv[1], i) && start < i)
			write(1, " ", 1);
		write(1, argv[1] + start, i - start);
	}
	write(1, "\n", 1);
	return (0);
}
