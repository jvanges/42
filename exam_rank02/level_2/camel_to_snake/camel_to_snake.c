/*
** camel_to_snake.c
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
	int		i;
	char	c;

	if (argc == 2)
	{
		i = 0;
		while (argv[1][i])
		{
			c = argv[1][i];
			if (c >= 'A' && c <= 'Z')
			{
				write(1, "_", 1);
				c = c + 32;
			}
			write(1, &c, 1);
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
