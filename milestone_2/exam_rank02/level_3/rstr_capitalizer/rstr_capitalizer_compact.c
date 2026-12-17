/*
** rstr_capitalizer_compact.c
** Auteur : jvan-ges
** Version compacte de rstr_capitalizer, sans variable temporaire.
*/

#include <unistd.h>

/*
** La chaîne est modifiée directement. Chaque majuscule est d'abord convertie
** en minuscule. Si le caractère suivant est un espace, une tabulation ou la
** fin de la chaîne, la dernière lettre du mot est convertie en majuscule.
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
		rstr_cap_compact(argv[i]);
		write(1, "\n", 1);
		i++;
	}
	if (argc == 1)
		write(1, "\n", 1);
	return (0);
}
