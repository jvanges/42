/*
** repeat_alpha.c
** auteur : jvan-ges
** Programme qui répète chaque lettre autant de fois que son index
** alphabétique (a->1, b->2, ..., Z->26), les autres caractères une fois.
*/

#include <unistd.h>

/*
** Affiche n copies du caractère c.
*/
static void	put_nchar(char c, int n)
{
	while (n > 0)
	{
		write(1, &c, 1);
		n--;
	}
}

/*
** Pour une lettre, son index alphabétique = position dans l'alphabet
** (1 pour 'a'/'A', 26 pour 'z'/'Z'). Les autres caractères sont
** affichés une seule fois, sans transformation.
*/
static void	repeat_alpha(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			put_nchar(str[i], str[i] - 'a' + 1);
		else if (str[i] >= 'A' && str[i] <= 'Z')
			put_nchar(str[i], str[i] - 'A' + 1);
		else
			write(1, &str[i], 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		repeat_alpha(argv[1]);
	write(1, "\n", 1);
	return (0);
}
