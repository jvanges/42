/*
** first_word.c
** auteur : jvan-ges
** Programme qui affiche le premier mot d'une chaîne, suivi d'un '\n'.
*/

#include <unistd.h>

/*
** On saute les espaces et tabulations en tête de chaîne,
** puis on écrit les caractères du premier mot
** (jusqu'au prochain espace, tab ou fin de chaîne).
*/
static void	first_word(char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	while (str[i] != ' ' && str[i] != '\t' && str[i] != '\0')
	{
		write(1, &str[i], 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		first_word(argv[1]);
	write(1, "\n", 1);
	return (0);
}
