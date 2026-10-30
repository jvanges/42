/*
** alpha_mirror.c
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
	int		i;
	char	c;

	if (argc == 2)
	{
		i = 0;
		while (argv[1][i])
		{
			c = argv[1][i];
			if (c >= 'a' && c <= 'z')
				c = 'z' - (c - 'a');
			else if (c >= 'A' && c <= 'Z')
				c = 'Z' - (c - 'A');
			write(1, &c, 1);
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
