/*
** rostring_lisible.c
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
		while (str[i] && str[i] != ' ' && str[i] != '\t')
		{
			write(1, &str[i], 1);
			i++;
		}
		printed = 1;
	}
	if (printed)
		write(1, " ", 1);
	while (first_start < first_end)
	{
		write(1, &str[first_start], 1);
		first_start++;
	}
}

int	main(int argc, char **argv)
{
	if (argc >= 2)
		rostring(argv[1]);
	write(1, "\n", 1);
	return (0);
}
