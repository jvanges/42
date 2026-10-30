/*
** search_and_replace.c
** auteur : jvan-ges
** Programme qui remplace dans une chaîne toutes les occurrences d'un
** caractère par un autre, puis affiche le résultat suivi d'un '\n'.
*/

#include <unistd.h>

/*
** Parcours de la chaîne : chaque caractère égal à "search" est
** remplacé par "replace", les autres sont recopiés tels quels.
*/
static void	search_and_replace(char *str, char search, char replace)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == search)
			write(1, &replace, 1);
		else
			write(1, &str[i], 1);
		i++;
	}
}

/*
** Le sujet exige exactement 3 arguments, et le 2e comme le 3e doivent
** être des caractères uniques (chaînes de longueur 1) : sinon on
** affiche simplement un '\n' (cf. exemple avec "art" et "zul").
*/
int	main(int argc, char **argv)
{
	if (argc == 4
		&& argv[2][0] != '\0' && argv[2][1] == '\0'
		&& argv[3][0] != '\0' && argv[3][1] == '\0')
		search_and_replace(argv[1], argv[2][0], argv[3][0]);
	write(1, "\n", 1);
	return (0);
}
