/*
** rstr_capitalizer.c
** Auteur : jvan-ges
** Met en majuscule la dernière lettre de chaque mot, le reste en minuscule.
*/

#include <unistd.h>

/*
** Chaque majuscule est d'abord convertie en minuscule. Si le caractère
** suivant est un espace, une tabulation ou la fin de la chaîne, la dernière
** lettre du mot est convertie en majuscule. Les autres caractères restent
** inchangés.
*/
void	rstr_cap(char *str)
{
	char	c;

	while (*str)
	{
		c = *str;
		if (c >= 'A' && c <= 'Z')
			c += 32;
		if ((str[1] == ' ' || str[1] == '\t' || str[1] == '\0') && c >= 'a' && c <= 'z')
			c -= 32;
		write(1, &c, 1);
		str++;
	}
}

/*
** Version compacte, sans variable temporaire : la chaîne est modifiée
** directement. Chaque majuscule est d'abord convertie en minuscule. Si le
** caractère suivant est un espace, une tabulation ou la fin de la chaîne,
** la dernière lettre du mot est convertie en majuscule.
*/
void	rstr_cap_compact(char *str)
{
	while (*str)
	{
		if (*str >= 'A' && *str <= 'Z')
			*str += 32;
		if ((str[1] == ' ' || str[1] == '\t' || str[1] == '\0') && *str >= 'a' && *str <= 'z')
			*str -= 32;
		write(1, str, 1);
		str++;
	}
}

/* Chaque argument est suivi d'un retour à la ligne, même sans paramètre. */
int	main(int argc, char **argv)
{
	int	i = 1;
	while (i < argc)
	{
		rstr_cap(argv[i]);
		write(1, "\n", 1);
		i++;
	}
	if (argc == 1)
		write(1, "\n", 1);
	return (0);
}
