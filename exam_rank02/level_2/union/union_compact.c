/*
** union_compact.c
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
int	main(int argc, char **argv)
{
	char	seen[256] = {0};
	int		i;

	if (argc == 3)
	{
		i = 0;
		while (argv[1][i])
		{
			if (!seen[(unsigned char)argv[1][i]])
			{
				seen[(unsigned char)argv[1][i]] = 1;
				write(1, &argv[1][i], 1);
			}
			i++;
		}
		i = 0;
		while (argv[2][i])
		{
			if (!seen[(unsigned char)argv[2][i]])
			{
				seen[(unsigned char)argv[2][i]] = 1;
				write(1, &argv[2][i], 1);
			}
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
