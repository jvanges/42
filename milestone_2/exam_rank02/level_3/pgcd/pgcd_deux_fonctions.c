/*
** pgcd_deux_fonctions.c
** Auteur : jvan-ges
** Affiche le plus grand commun diviseur de deux entiers strictement positifs.
*/

#include <stdio.h>
#include <stdlib.h>

/*
** Algorithme d'Euclide : a prend l'ancienne valeur de b, puis b devient
** le reste de la division. Quand b est nul, a contient le PGCD.
*/
static int	ft_pgcd(int a, int b)
{
	int	tmp;

	while (b != 0)
	{
		tmp = b;
		b = a % b;
		a = tmp;
	}
	return (a);
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		printf("%d", ft_pgcd(atoi(argv[1]), atoi(argv[2])));
	printf("\n");
	return (0);
}
