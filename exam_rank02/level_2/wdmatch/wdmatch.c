/*
** wdmatch.c
** Auteur : jvan-ges
** Vérifie si la 1re chaîne peut s'écrire avec les caractères de la 2e
** en respectant leur ordre ; si oui, l'affiche, sinon un simple newline.
*/

#include <unistd.h>

/*
** C'est un test de sous-séquence : deux indices avancent, i sur le mot
** cherché, j sur la chaîne source. Chaque fois que les caractères
** coïncident, on valide une lettre du mot (i++). À la fin du balayage
** de la source, si i a atteint la fin du mot, toutes ses lettres ont
** été trouvées dans l'ordre : on peut l'afficher.
*/
int	main(int argc, char **argv)
{
	int	i;
	int	j;

	if (argc == 3)
	{
		i = 0;
		j = 0;
		while (argv[1][i] && argv[2][j])
		{
			if (argv[1][i] == argv[2][j])
				i++;
			j++;
		}
		if (argv[1][i] == '\0')
		{
			i = 0;
			while (argv[1][i])
				write(1, &argv[1][i++], 1);
		}
	}
	write(1, "\n", 1);
	return (0);
}
