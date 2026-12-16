/*
** fprime.c
** Auteur : jvan-ges
** Affiche la décomposition en facteurs premiers de l'argument, suivie d'un '\n'.
*/

#include <stdio.h>
#include <stdlib.h>

/*
** Algorithme : on essaie les diviseurs div à partir de 2.
** Quand div divise nbr, on l'affiche (avec '*' sauf si c'est le dernier
** facteur), on divise nbr et on réessaie le même div (facteur répété).
** Sinon on passe au diviseur suivant. La boucle s'arrête quand div dépasse
** nbr. Le cas particulier nbr == 1 doit afficher "1".
*/
static void	print_factors(int nbr)
{
	int	div = 2;

	if (nbr == 1)
		printf("1");
	while (nbr >= div)
	{
		if (nbr % div == 0)
		{
			printf("%d", div);
			if (nbr != div)
				printf("*");
			nbr /= div;
		}
		else
			div++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		print_factors(atoi(argv[1]));
	printf("\n");
	return (0);
}
