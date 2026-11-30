/*
** expand_str.c
** Auteur : jvan-ges
** Affiche la chaîne avec exactement trois espaces entre les mots.
*/

#include <unistd.h>

/*
** On parcourt la chaîne avec l'indice i : chaque mot est affiché précédé
** de trois espaces si ce n'est pas le premier. Les séparateurs d'origine
** sont ignorés et aucun espace n'est ajouté aux extrémités.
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
					write(1, "   ", 3);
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
