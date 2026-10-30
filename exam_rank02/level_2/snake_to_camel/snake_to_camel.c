/*
** snake_to_camel.c
** Auteur : jvan-ges
** Convertit une chaîne snake_case en lowerCamelCase (programme).
*/

#include <unistd.h>

/*
** Le '_' est le séparateur de mots : on ne l'affiche pas, mais il indique
** que la lettre suivante doit passer en majuscule (-32 dans la table
** ASCII). Un drapeau "capitalize" retarde la décision : quand on rencontre
** une lettre après un '_', on l'écrit en majuscule et on retire le drapeau.
*/
int	main(int argc, char **argv)
{
	int		i;
	int		cap;
	char	c;

	if (argc == 2)
	{
		i = 0;
		cap = 0;
		while (argv[1][i])
		{
			c = argv[1][i];
			if (c == '_')
				cap = 1;
			else
			{
				if (cap && c >= 'a' && c <= 'z')
					c = c - 32;
				cap = 0;
				write(1, &c, 1);
			}
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
