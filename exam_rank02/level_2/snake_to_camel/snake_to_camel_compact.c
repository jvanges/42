/*
** snake_to_camel_compact.c
** Auteur : jvan-ges
** Convertit une chaîne snake_case en lowerCamelCase (programme).
*/

#include <unistd.h>

/*
** Le '_' est le séparateur de mots : on ne l'affiche pas, mais il indique
** que la lettre suivante doit passer en majuscule (-32 dans la table ASCII).
** Le drapeau uppercase retarde la conversion jusqu'au prochain caractère ;
** celui-ci est ensuite affiché et le drapeau est remis à zéro.
*/
int	main(int argc, char **argv)
{
	int	uppercase = 0;

	if (argc == 2)
	{
		while (argv[1][0])
		{
			if (argv[1][0] == '_')
				uppercase = 1;
			else
			{
				if (uppercase && argv[1][0] >= 'a' && argv[1][0] <= 'z')
					argv[1][0] -= 32;
				uppercase = 0;
				write(1, argv[1], 1);
			}
			argv[1]++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
