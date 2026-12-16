/*
** str_capitalizer_autre.c
** Auteur : jvan-ges
** Met en majuscule la première lettre de chaque mot, le reste en minuscule.
*/

#include <unistd.h>

/*
** Chaque majuscule est d'abord convertie en minuscule. prev mémorise le
** caractère précédent : une lettre après un espace ou une tabulation est
** convertie en majuscule. L'espace initial gère le début de la chaîne.
*/
void	str_cap(char *str)
{
	char	c;
	char	prev = ' ';

	while (*str)
	{
		c = *str;
		if (c >= 'A' && c <= 'Z')
			c += 32;
		if ((prev == ' ' || prev == '\t') && c >= 'a' && c <= 'z')
			c -= 32;
		write(1, &c, 1);
		prev = *str;
		str++;
	}
}

/* Chaque argument est suivi d'un retour à la ligne, même sans paramètre. */
int	main(int argc, char **argv)
{
	int	i = 1;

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
