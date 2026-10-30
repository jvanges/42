/*
** expand_str.c
** Auteur : jvan-ges
** Affiche la chaîne avec exactement trois espaces entre les mots.
*/

#include <unistd.h>

/* Un mot est délimité par des espaces/tabs ou les extrémités de la chaîne. */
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
** Même logique que epur_str, mais on insère trois espaces entre les mots
** au lieu d'un seul.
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
					write(1, "   ", 3);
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
