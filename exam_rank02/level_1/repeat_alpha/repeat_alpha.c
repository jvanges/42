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
	while (*str)
	{
		if (*str >= 'a' && *str <= 'z')
			put_nchar(*str, *str - 'a' + 1);
		else if (*str >= 'A' && *str <= 'Z')
			put_nchar(*str, *str - 'A' + 1);
		else
			write(1, str, 1);
		str++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		repeat_alpha(argv[1]);
	write(1, "\n", 1);
	return (0);
}
