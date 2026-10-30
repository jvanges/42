/*
** inter.c
** Auteur : jvan-ges
** Affiche, sans doublons et dans l'ordre de la 1re chaîne, les caractères
** présents dans les deux chaînes passées en argument.
*/

#include <unistd.h>

/*
** Vérifie si c n'apparaît pas déjà dans s aux positions [0, pos[,
** c'est-à-dire si c'est la première occurrence de c dans la chaîne.
*/
static int	is_first_occurrence(char *s, char c, int pos)
{
	int	i;

	i = 0;
	while (i < pos)
	{
		if (s[i] == c)
			return (0);
		i++;
	}
	return (1);
}

/*
** Pour chaque caractère de la première chaîne : s'il s'agit de sa première
** occurrence et qu'il existe dans la seconde chaîne, on l'affiche une fois.
** Le programme se termine toujours par un retour à la ligne.
*/
int	main(int argc, char **argv)
{
	int	i;
	int	j;

	if (argc == 3)
	{
		i = 0;
		while (argv[1][i])
		{
			j = 0;
			while (argv[2][j])
			{
				if (argv[1][i] == argv[2][j]
					&& is_first_occurrence(argv[1], argv[1][i], i))
				{
					write(1, &argv[1][i], 1);
					break ;
				}
				j++;
			}
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
