/*
** rev_print.c
** auteur : jvan-ges
** Programme qui affiche son argument à l'envers, suivi d'un '\n'.
*/

#include <unistd.h>

/*
** On trouve d'abord la longueur de la chaîne (sans compter le '\0'),
** puis on parcourt la chaîne de l'arrière vers l'avant en écrivant
** chaque caractère.
*/
static void	rev_print(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	while (i > 0)
	{
		i--;
		write(1, &str[i], 1);
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rev_print(argv[1]);
	write(1, "\n", 1);
	return (0);
}
