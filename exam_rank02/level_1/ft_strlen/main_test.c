// NE PAS RENDRE — fichier de test

#include <stdio.h>
#include <string.h>

int	ft_strlen(char *str);

/*
** Comparaison avec le strlen de la libc sur plusieurs cas,
** dont la chaîne vide.
*/
int	main(void)
{
	int	errors;

	errors = 0;
	errors += (ft_strlen("") != (int)strlen(""));
	errors += (ft_strlen("a") != (int)strlen("a"));
	errors += (ft_strlen("Hello, 42!") != (int)strlen("Hello, 42!"));
	errors += (ft_strlen("\t  espaces et tabs  \t")
			!= (int)strlen("\t  espaces et tabs  \t"));
	errors += (ft_strlen("une chaine un peu plus longue pour tester")
			!= (int)strlen("une chaine un peu plus longue pour tester"));
	printf("strlen vide       : %d (attendu 0)\n", ft_strlen(""));
	printf("strlen \"a\"        : %d (attendu 1)\n", ft_strlen("a"));
	printf("tous les tests    : %s\n", errors == 0 ? "OK" : "KO");
	return (errors != 0);
}
