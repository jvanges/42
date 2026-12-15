/*
** union.c
** Auteur : jvan-ges
** Affiche sans doublons, dans l'ordre d'apparition, les caractères
** présents dans l'une ou l'autre des deux chaînes passées en argument.
*/

#include <unistd.h>

/*
** Un tableau de 256 drapeaux mémorise les caractères déjà affichés.
** On balaye la première chaîne puis la seconde : tout caractère jamais vu
** est écrit et marqué. Le tableau est partagé entre les deux parcours,
** ce qui supprime aussi les doublons présents dans les deux chaînes.
*/
void	ft_union(char *s1, char *s2)
{
	int	vu[256] = {0};
	int	i = 0;

	while (s1[i])
	{
		if (vu[(unsigned char)s1[i]] == 0)
		{
			vu[(unsigned char)s1[i]] = 1;
			write(1, &s1[i], 1);
		}
		i++;
	}
	i = 0;
	while (s2[i])
	{
		if (vu[(unsigned char)s2[i]] == 0)
		{
			vu[(unsigned char)s2[i]] = 1;
			write(1, &s2[i], 1);
		}
		i++;
	}
}

int	main(int ac, char **av)
{
	if (ac == 3)
		ft_union(av[1], av[2]);
	write(1, "\n", 1);
	return (0);
}
