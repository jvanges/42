/*
** pgcd.c
** Auteur : jvan-ges
** Affiche le plus grand commun diviseur de deux entiers strictement positifs.
*/

#include <stdio.h>
#include <stdlib.h>

/*
** PGCD par l'algorithme d'Euclide : on remplace le plus grand nombre par
** le reste de la division jusqu'à un reste nul ; le dernier reste non nul
** est le PGCD.
*/
int	main(int argc, char **argv)
{
	int	a;
	int	b;
	int	tmp;

	if (argc == 3)
	{
		a = atoi(argv[1]);
		b = atoi(argv[2]);
		while (b != 0)
		{
			tmp = b;
			b = a % b;
			a = tmp;
		}
		printf("%d\n", a);
	}
	else
		printf("\n");
	return (0);
}
