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

	while (*str)
	{
		c = to_lower(*str);
		if ((is_space(str[1]) || str[1] == '\0')
			&& c >= 'a' && c <= 'z')
			c -= 32;
		write(1, &c, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	int	i = 1;

	while (i < argc)
	{
		rstr_cap(argv[i]);
		write(1, "\n", 1);
		i++;
	}
	if (argc <= 1)
		write(1, "\n", 1);
	return (0);
}
