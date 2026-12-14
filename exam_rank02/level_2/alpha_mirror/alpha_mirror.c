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
static void	alpha_mirror(char *str)
{
	while (*str)
	{
		if (*str >= 'a' && *str <= 'z')
			*str = 'z' - (*str - 'a');
		else if (*str >= 'A' && *str <= 'Z')
			*str = 'Z' - (*str - 'A');
		write(1, str, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		alpha_mirror(argv[1]);
	write(1, "\n", 1);
	return (0);
}
