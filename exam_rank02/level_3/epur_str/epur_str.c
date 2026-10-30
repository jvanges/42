/*
** epur_str.c
** Auteur : jvan-ges
** Affiche la chaîne en réduisant les espaces/tabs à un seul espace.
*/

#include <unistd.h>

/* Un séparateur de mot (word) est un espace ou une tabulation. */
static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static void	ft_putstr_len(char *start, char *end)
{
	while (start < end)
		write(1, start++, 1);
}

/*
** On parcourt la chaîne : à chaque mot rencontré, on l'affiche précédé
** d'un espace si ce n'est pas le premier, ce qui garantit exactement un
** espace entre mots et aucun espace aux extrémités.
*/
int	main(int argc, char **argv)
{
	char	*s;
	char	*start;
	int		first;

	if (argc == 2)
	{
		s = argv[1];
		first = 1;
		while (*s)
		{
			if (!is_space(*s))
			{
				start = s;
				while (*s && !is_space(*s))
					s++;
				if (!first)
					write(1, " ", 1);
				ft_putstr_len(start, s);
				first = 0;
			}
			else
				s++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
