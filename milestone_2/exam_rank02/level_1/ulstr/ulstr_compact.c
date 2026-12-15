/*
** ulstr_compact.c
** auteur : jvan-ges
** Programme qui inverse la casse de chaque lettre de son argument
** (minuscule <-> majuscule), les autres caractères sont inchangés.
*/

#include <unistd.h>

/*
** Inversion de casse : on écrit directement dans chaque branche de
** condition. Pour une lettre, on construit le caractère converti à la
** volée (c + 32 ou c - 32, la différence ASCII entre minuscule et
** majuscule) et on passe son adresse à write via un tableau temporaire
** d'un octet, ou, plus simplement ici, via une variable locale à portée
** minimale. Les autres caractères sont écrits tels quels.
*/
static void	ulstr(char *str)
{
	while (*str)
	{
		if (*str >= 'a' && *str <= 'z')
			write(1, &(char){*str - 32}, 1);
		else if (*str >= 'A' && *str <= 'Z')
			write(1, &(char){*str + 32}, 1);
		else
			write(1, str, 1);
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
