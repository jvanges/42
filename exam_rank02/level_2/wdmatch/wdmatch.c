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
static void	print_wdmatch(char *word, char *source)
{
	int	i = 0;
	int	j = 0;

	while (word[i] && source[j])
	{
		if (word[i] == source[j])
			i++;
		j++;
	}
	if (word[i] == '\0')
		write(1, word, i);
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		print_wdmatch(argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
