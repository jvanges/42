/*
** union.c
** Auteur : jvan-ges
** Affiche sans doublons, dans l'ordre d'apparition, les caractères
** présents dans l'une ou l'autre des deux chaînes passées en argument.
*/

#include <unistd.h>

/*
** Un tableau de 256 drapeaux (un par valeur d'octet possible) mémorise
** les caractères déjà affichés. On balaye la première chaîne puis la
** seconde : tout caractère jamais vu est écrit et marqué. L'ordre
** d'affichage est donc celui de la ligne de commande, comme demandé.
*/
static void	print_unique(char *str, char *seen)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!seen[(unsigned char)str[i]])
		{
			seen[(unsigned char)str[i]] = 1;
			write(1, &str[i], 1);
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	char	seen[256];
	int		i;

	if (argc == 3)
	{
		i = 0;
		while (i < 256)
			seen[i++] = 0;
		print_unique(argv[1], seen);
		print_unique(argv[2], seen);
	}
	write(1, "\n", 1);
	return (0);
}
