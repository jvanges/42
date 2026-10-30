/*
** rstr_capitalizer.c
** Auteur : jvan-ges
** Met en majuscule la dernière lettre de chaque mot, le reste en minuscule.
*/

#include <unistd.h>

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static int	is_letter(char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

static char	to_lower(char c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}

/*
** Stratégie : on affiche la chaîne caractère par caractère, tout en
** minuscules, sauf quand un caractère est une lettre et que le suivant
** est un séparateur ou la fin de la chaîne -- c'est alors la dernière
** lettre d'un mot, qu'on affiche en majuscule.
*/
static void	rstr_cap(char *str)
{
	char	c;
	int		i;

	i = 0;
	while (str[i])
	{
		c = to_lower(str[i]);
		if (is_letter(str[i]) && (is_space(str[i + 1]) || str[i + 1] == '\0'))
			c -= 32;
		write(1, &c, 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	int	i;

	if (argc > 1)
	{
		i = 1;
		while (i < argc)
		{
			rstr_cap(argv[i]);
			write(1, "\n", 1);
			i++;
		}
	}
	else
		write(1, "\n", 1);
	return (0);
}
