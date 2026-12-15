/*
** rotone.c
** auteur : jvan-ges
** Programme qui remplace chaque lettre de son argument par la lettre
** suivante dans l'alphabet ('z' devient 'a', 'Z' devient 'A').
*/

#include <unistd.h>

/*
** Rotation de 1 position : on ramène la lettre sur 0-25, on ajoute 1,
** le modulo 26 renvoie 'z'/'Z' vers 'a'/'A'. Les autres caractères
** sont affichés tels quels dans un caractère temporaire.
*/
static void	rotone(char *str)
{
	char	c;

	while (*str)
	{
		if (*str >= 'a' && *str <= 'z')
			c = (*str - 96) % 26 + 'a';
		else if (*str >= 'A' && *str <= 'Z')
			c = (*str - 64) % 26 + 'A';
		else
			c = *str;
		write(1, &c, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rotone(argv[1]);
	write(1, "\n", 1);
	return (0);
}
