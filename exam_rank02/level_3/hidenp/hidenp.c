/*
** hidenp.c
** Auteur : jvan-ges
** Affiche 1 si s1 est cachée dans s2 (sous-séquence), 0 sinon.
*/

#include <unistd.h>

/*
** s1 est cachée dans s2 si on retrouve chaque caractère de s1 dans s2,
** dans le même ordre. On avance dans s2 jusqu'à trouver le caractère
** courant de s1 ; si on atteint la fin de s2, c'est perdu.
*/
int	main(int argc, char **argv)
{
	char	*s1;
	char	*s2;

	if (argc == 3)
	{
		s1 = argv[1];
		s2 = argv[2];
		while (*s1 && *s2)
		{
			if (*s1 == *s2)
				s1++;
			s2++;
		}
		if (*s1 == '\0')
			write(1, "1", 1);
		else
			write(1, "0", 1);
	}
	write(1, "\n", 1);
	return (0);
}
