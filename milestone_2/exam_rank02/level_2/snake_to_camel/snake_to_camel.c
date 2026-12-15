/*
** snake_to_camel.c
** Auteur : jvan-ges
** Convertit une chaîne snake_case en lowerCamelCase (programme).
*/

#include <unistd.h>

/*
** Quand un '_' est rencontré, on avance directement sur la lettre suivante,
** on la passe en majuscule (-32 dans la table ASCII), puis on l'affiche.
** Les autres caractères sont recopiés tels quels. La chaîne snake_case est
** supposée valide : chaque '_' est donc suivi par une lettre minuscule.
*/
static void	snake_to_camel(char *str)
{
	while (*str)
	{
		if (*str == '_')
		{
			str++;
			if (*str >= 'a' && *str <= 'z')
				*str -= 32;
		}
		write(1, str, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		snake_to_camel(argv[1]);
	write(1, "\n", 1);
	return (0);
}
