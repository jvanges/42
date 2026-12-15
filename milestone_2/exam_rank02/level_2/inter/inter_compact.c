/*
** inter_compact.c
** Auteur : jvan-ges
** Affiche, sans doublons et dans l'ordre de la 1re chaîne, les caractères
** présents dans les deux chaînes passées en argument.
*/

#include <unistd.h>

/*
** Pour chaque caractère de la première chaîne, on vérifie d'abord qu'il ne
** s'agit pas d'un doublon en comparant les pointeurs s2 et s1. On recherche
** ensuite le caractère dans la seconde chaîne et on l'affiche s'il existe.
** Le programme se termine toujours par un retour à la ligne.
*/
int	main(int argc, char **argv)
{
	char	*s1;
	char	*s2;

	if (argc == 3)
	{
		s1 = argv[1];
		while (*s1)
		{
			s2 = argv[1];
			while (s2 < s1 && *s2 != *s1)
				s2++;
			if (s2 == s1)
			{
				s2 = argv[2];
				while (*s2 && *s2 != *s1)
					s2++;
				if (*s2)
					write(1, s1, 1);
			}
			s1++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
