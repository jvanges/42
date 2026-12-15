/*
** ulstr.c
** auteur : jvan-ges
** Programme qui inverse la casse de chaque lettre de son argument
** (minuscule <-> majuscule), les autres caractères sont inchangés.
*/

#include <unistd.h>

/*
** Inversion de casse : on affiche dans un caractère temporaire pour
** ne pas modifier la chaîne d'origine. On ajoute ou retranche 32,
** la différence ASCII entre une minuscule et sa majuscule.
*/
static void	ulstr(char *str)
{
	char	c;

	while (*str)
	{
		if (*str >= 'a' && *str <= 'z')
			c = *str - 32;
		else if (*str >= 'A' && *str <= 'Z')
			c = *str + 32;
		else
			c = *str;
		write(1, &c, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		ulstr(argv[1]);
	write(1, "\n", 1);
	return (0);
}
