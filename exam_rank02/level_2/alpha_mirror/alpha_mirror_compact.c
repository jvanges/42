/*
** alpha_mirror_compact.c
** Auteur : jvan-ges
** Affiche la chaîne passée en argument en remplaçant chaque lettre par
** son opposée dans l'alphabet (a devient z, M devient N, etc.).
*/

#include <unistd.h>

/*
** Le miroir alphabétique se calcule par une symétrie par rapport au centre
** de l'alphabet : 'z' - (c - 'a') renvoie, depuis la fin, la lettre située
** à la même distance que c depuis le début. Les autres caractères sont
** affichés tels quels.
*/
int	main(int argc, char **argv)
{
	if (argc == 2)
	{
		while (argv[1][0])
		{
			if (argv[1][0] >= 'a' && argv[1][0] <= 'z')
				argv[1][0] = 'z' - (argv[1][0] - 'a');
			else if (argv[1][0] >= 'A' && argv[1][0] <= 'Z')
				argv[1][0] = 'Z' - (argv[1][0] - 'A');
			write(1, argv[1]++, 1);
		}
	}
	write(1, "\n", 1);
	return (0);
}
