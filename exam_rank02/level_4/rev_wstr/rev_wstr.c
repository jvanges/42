/*
** rev_wstr.c
** Auteur : jvan-ges
** Affiche les mots de l'argument dans l'ordre inversé, suivis d'un '\n'.
*/

#include <unistd.h>

/*
** Algorithme : on parcourt la chaîne de la fin vers le début.
** Pour chaque mot rencontré : on saute les espaces/tabulations, on mémorise
** la fin du mot, on recule jusqu'à son début, puis on l'écrit lettre par
** lettre. Un espace sépare les mots (seulement s'il reste un mot après).
*/
static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static void	print_word(char *str, int start, int end)
{
	while (start <= end)
	{
		write(1, &str[start], 1);
		start++;
	}
}

int	main(int argc, char **argv)
{
	int	i;
	int	end;
	int	first;

	if (argc == 2)
	{
		i = 0;
		while (argv[1][i])
			i++;
		i--;
		first = 1;
		while (i >= 0)
		{
			while (i >= 0 && is_space(argv[1][i]))
				i--;
			if (i < 0)
				break ;
			end = i;
			while (i >= 0 && !is_space(argv[1][i]))
				i--;
			if (!first)
				write(1, " ", 1);
			print_word(argv[1], i + 1, end);
			first = 0;
		}
	}
	write(1, "\n", 1);
	return (0);
}
