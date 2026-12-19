/*
** snake_to_camel_explicite.c
** Auteur : jvan-ges
** Convertit une chaîne snake_case en lowerCamelCase (programme).
*/

#include <unistd.h>

static void	snake_to_camel(char *str)
{
	int		i = 0;
	char	c;

	while (str[i])
	{
		c = str[i];
		if (c == '_')
		{
			i++;
			c = str[i] - 32;
		}
		write(1, &c, 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		snake_to_camel(argv[1]);
	write(1, "\n", 1);
	return (0);
}
