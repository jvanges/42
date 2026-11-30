/*
** hidenp.c
** Auteur : jvan-ges
** Affiche 1 si s1 est cachée dans s2 (sous-séquence), 0 sinon.
*/

#include <unistd.h>

/*
** s1 est cachée dans s2 si on retrouve chaque caractère de s1 dans s2,
** dans le même ordre. Les indices i et j avancent sur les deux chaînes.
** Le programme affiche 0 si le nombre d'arguments est incorrect, puis un
** retour à la ligne dans tous les cas.
*/
int	main(int argc, char **argv)
{
	int	i = 0;
	int	j = 0;

	if (argc == 3)
	{
		while (argv[1][i] && argv[2][j])
		{
			if (argv[1][i] == argv[2][j])
				i++;
			j++;
		}
		if (argv[1][i] == '\0')
			write(1, "1", 1);
		else
			write(1, "0", 1);
	}
	else
		write(1, "0", 1);
	write(1, "\n", 1);
	return (0);
}
