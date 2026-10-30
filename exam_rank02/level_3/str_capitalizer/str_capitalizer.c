/*
** str_capitalizer.c
** Auteur : jvan-ges
** Met en majuscule la première lettre de chaque mot, le reste en minuscule.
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
** On affiche tout en minuscules, sauf le caractère qui suit un
** espace/tab (ou le début de la chaîne) : s'il est une lettre minuscule,
** on l'affiche en majuscule.
*/
static void	str_cap(char *str)
{
	char	c;
	int		i;

	i = 0;
	while (str[i])
	{
		c = to_lower(str[i]);
		if ((i == 0 || is_space(str[i - 1])) && c >= 'a' && c <= 'z')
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
			str_cap(argv[i]);
			write(1, "\n", 1);
			i++;
		}
	}
	else
		write(1, "\n", 1);
	return (0);
}
