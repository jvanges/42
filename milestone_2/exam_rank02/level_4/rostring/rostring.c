/*
** rostring.c
** Auteur : jvan-ges
** Affiche la chaîne pivotée d'un mot vers la gauche (le 1er mot passe en dernier).
*/

#include <unistd.h>

/*
** Algorithme : on isole le premier mot (entre first_start et first_end),
** puis on affiche tous les mots suivants séparés par UN seul espace, puis le
** premier mot à la fin. Les espaces/tabulations en trop sont ignorés.
*/
static void	rostring(char *str)
{
	int	i = 0;
	int	first_start;
	int	first_end;
	int	word_start;
	int	printed = 0;

	while (str[i] == ' ' || str[i] == '\t')
		i++;
	first_start = i;
	while (str[i] && str[i] != ' ' && str[i] != '\t')
		i++;
	first_end = i;
	while (str[i])
	{
		while (str[i] == ' ' || str[i] == '\t')
			i++;
		if (!str[i])
			break ;
		if (printed)
			write(1, " ", 1);
		word_start = i;
		while (str[i] && str[i] != ' ' && str[i] != '\t')
			i++;
		write(1, str + word_start, i - word_start);
		printed = 1;
	}
	if (printed && first_end > first_start)
		write(1, " ", 1);
	write(1, str + first_start, first_end - first_start);
}

int	main(int argc, char **argv)
{
	if (argc >= 2)
		rostring(argv[1]);
	write(1, "\n", 1);
	return (0);
}
