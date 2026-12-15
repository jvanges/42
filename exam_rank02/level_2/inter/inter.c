/*
** inter.c
** Auteur : jvan-ges
** Affiche, sans doublons et dans l'ordre de la 1re chaîne, les caractères
** présents dans les deux chaînes passées en argument.
*/

#include <unistd.h>

/*
** Pour chaque caractère de av[1], deja_vu indique s'il a déjà été rencontré
** dans les caractères précédents, tandis que trouve indique sa présence dans
** av[2]. On ne l'affiche que s'il est nouveau et présent dans les deux chaînes.
** Le programme se termine toujours par un retour à la ligne.
*/
int	main(int ac, char **av)
{
	int	i = 0;
	int	j;
	int	deja_vu;
	int	trouve;

	if (ac == 3)
	{
		while (av[1][i])
		{
			deja_vu = 0;
			j = 0;
			while (j < i)
			{
				if (av[1][j] == av[1][i])
					deja_vu = 1;
				j++;
			}
			trouve = 0;
			j = 0;
			while (av[2][j])
			{
				if (av[2][j] == av[1][i])
					trouve = 1;
				j++;
			}
			if (!deja_vu && trouve)
				write(1, &av[1][i], 1);
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
