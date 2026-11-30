/*
** str_capitalizer.c
** Auteur : jvan-ges
** Met en majuscule la première lettre de chaque mot, le reste en minuscule.
*/

#include <unistd.h>

/*
** Chaque majuscule est d'abord convertie en minuscule. Au début de la chaîne
** ou après un espace/une tabulation, une lettre minuscule est convertie en
** majuscule. Les autres caractères restent inchangés.
*/
void	str_cap(char *str)
{
	int		i;
	char	c;

	i = 0;
	while (str[i])
	{
		c = str[i];
		if (c >= 'A' && c <= 'Z')
			c += 32;
		if ((i == 0 || str[i - 1] == ' ' || str[i - 1] == '\t')
			&& c >= 'a' && c <= 'z')
			c -= 32;
		write(1, &c, 1);
		i++;
	}
}

/* Chaque argument est suivi d'un retour à la ligne, même sans paramètre. */
int	main(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		str_cap(argv[i]);
		write(1, "\n", 1);
		i++;
	}
	if (argc == 1)
		write(1, "\n", 1);
	return (0);
}
