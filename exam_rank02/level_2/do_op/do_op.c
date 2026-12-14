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
static int	calculate(int a, char op, int b)
{
	if (op == '+')
		return (a + b);
	if (op == '-')
		return (a - b);
	if (op == '*')
		return (a * b);
	if (op == '/')
		return (a / b);
	if (op == '%')
		return (a % b);
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc == 4)
		printf("%d", calculate(atoi(argv[1]), argv[2][0], atoi(argv[3])));
	printf("\n");
	return (0);
}
