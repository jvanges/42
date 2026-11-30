/*
** epur_str.c
** Auteur : jvan-ges
** Affiche la chaîne en réduisant les espaces/tabs à un seul espace.
*/

#include <unistd.h>

/*
** On parcourt la chaîne avec l'indice i : chaque mot est affiché précédé
** d'un espace si ce n'est pas le premier. Cela garantit exactement un
** espace entre les mots et aucun espace aux extrémités.
*/
int	main(int argc, char **argv)
{
	int	i;
	int	first;

	first = 1;
	if (argc == 2)
	{
		i = 0;
		while (argv[1][i])
		{
			if (argv[1][i] != ' ' && argv[1][i] != '\t')
			{
				if (!first)
					write(1, " ", 1);
				while (argv[1][i] && argv[1][i] != ' ' && argv[1][i] != '\t')
					write(1, &argv[1][i++], 1);
				first = 0;
			}
			else
				i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
