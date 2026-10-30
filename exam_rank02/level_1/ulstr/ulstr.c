/*
** ulstr.c
** auteur : jvan-ges
** Programme qui inverse la casse de chaque lettre de son argument
** (minuscule <-> majuscule), les autres caractères sont inchangés.
*/

#include <unistd.h>

/*
** Inversion de casse : on affiche dans un caractère temporaire pour
** ne pas modifier la chaîne d'origine. La différence 'a' - 'A' vaut 32,
** mais l'expression 'c + ('a' - 'A')' reste plus lisible.
*/
static void	ulstr(char *str)
{
	char	c;
	int		i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			c = str[i] - ('a' - 'A');
		else if (str[i] >= 'A' && str[i] <= 'Z')
			c = str[i] + ('a' - 'A');
		else
			c = str[i];
		write(1, &c, 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		ulstr(argv[1]);
	write(1, "\n", 1);
	return (0);
}
