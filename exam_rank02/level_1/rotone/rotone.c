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
	int		i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			c = (str[i] - 'a' + 1) % 26 + 'a';
		else if (str[i] >= 'A' && str[i] <= 'Z')
			c = (str[i] - 'A' + 1) % 26 + 'A';
		else
			c = str[i];
		write(1, &c, 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rotone(argv[1]);
	write(1, "\n", 1);
	return (0);
}
