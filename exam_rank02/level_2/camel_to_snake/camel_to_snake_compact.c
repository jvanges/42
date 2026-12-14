/*
** camel_to_snake_compact.c
** Auteur : jvan-ges
** Convertit une chaîne lowerCamelCase en snake_case (programme).
*/

#include <unistd.h>

/*
** Parcours simple : chaque majuscule marque le début d'un nouveau mot,
** donc on écrit un '_' puis la lettre transformée en minuscule (+32 dans
** la table ASCII). Tout autre caractère est recopié tel quel.
** Inutile d'allouer de mémoire : l'affichage se fait au fil de l'eau.
*/
int	main(int argc, char **argv)
{
	if (argc == 2)
	{
		while (argv[1][0])
		{
			if (argv[1][0] >= 'A' && argv[1][0] <= 'Z')
			{
				write(1, "_", 1);
				argv[1][0] += 32;
			}
			write(1, argv[1]++, 1);
		}
	}
	write(1, "\n", 1);
	return (0);
}
