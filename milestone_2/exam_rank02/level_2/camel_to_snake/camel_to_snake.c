/*
** camel_to_snake.c
** Auteur : jvan-ges
** Convertit une chaîne lowerCamelCase en snake_case (programme).
*/

#include <unistd.h>

/*
** Parcours simple : chaque majuscule marque le début d'un nouveau mot,
** donc on écrit un '_' puis la lettre transformée en minuscule (+32 dans
** la table ASCII). Tout autre caractère est recopié tel quel.
** Inutile d'allouer de mémoire : l'affichage se fait au fil de l'eau.
*/
static void	camel_to_snake(char *str)
{
	while (*str)
	{
		if (*str >= 'A' && *str <= 'Z')
		{
			write(1, "_", 1);
			*str += 32;
		}
		write(1, str, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		camel_to_snake(argv[1]);
	write(1, "\n", 1);
	return (0);
}
