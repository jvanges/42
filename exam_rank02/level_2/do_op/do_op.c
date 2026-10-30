/*
** do_op.c
** Auteur : jvan-ges
** Calcule et affiche le résultat de l'opération demandée :
** ./do_op <nb1> <opérateur> <nb2>
*/

#include <stdio.h>
#include <stdlib.h>

/*
** L'opérateur est le seul caractère du 2e argument : on le compare aux
** cinq opérateurs autorisés et on applique l'opération correspondante.
** Le sujet garantit des entrées valides, donc pas de validation à faire.
*/
int	main(int argc, char **argv)
{
	int	a;
	int	b;

	if (argc == 4)
	{
		a = atoi(argv[1]);
		b = atoi(argv[3]);
		if (argv[2][0] == '+')
			printf("%d", a + b);
		else if (argv[2][0] == '-')
			printf("%d", a - b);
		else if (argv[2][0] == '*')
			printf("%d", a * b);
		else if (argv[2][0] == '/')
			printf("%d", a / b);
		else if (argv[2][0] == '%')
			printf("%d", a % b);
	}
	printf("\n");
	return (0);
}
