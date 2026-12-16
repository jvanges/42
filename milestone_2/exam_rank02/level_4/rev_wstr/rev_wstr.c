/*
** rev_wstr.c
** Auteur : jvan-ges
** Affiche les mots de l'argument dans l'ordre inversé, suivis d'un '\n'.
*/

#include <unistd.h>

/*
** Algorithme : on parcourt la chaîne de la fin vers le début.
** Pour chaque mot rencontré : on saute les espaces/tabulations, on mémorise
** la fin du mot, on recule jusqu'à son début, puis on l'écrit. Un espace
** sépare les mots (seulement s'il reste un mot après).
*/
static void	rev_wstr(char *str)
{
	int	i = 0;
	int	end;
	int	start;
	int	len;
	int	first = 1;

	while (str[i])
		i++;
	i--;
	while (i >= 0)
	{
		while (i >= 0 && (str[i] == ' ' || str[i] == '\t'))
			i--;
		if (i < 0)
			break ;
		end = i;
		while (i >= 0 && str[i] != ' ' && str[i] != '\t')
			i--;
		start = i + 1;
		len = end - start + 1;
		if (!first)
			write(1, " ", 1);
		write(1, str + start, len);
		first = 0;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rev_wstr(argv[1]);
	write(1, "\n", 1);
	return (0);
}
