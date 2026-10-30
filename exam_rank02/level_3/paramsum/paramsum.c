/*
** paramsum.c
** Auteur : jvan-ges
** Affiche le nombre d'arguments passés au programme (write uniquement).
*/

#include <unistd.h>

/* printf n'est pas autorisé : on affiche l'entier chiffre par chiffre. */
static void	ft_putnbr(int n)
{
	char	c;

	if (n >= 10)
		ft_putnbr(n / 10);
	c = (n % 10) + '0';
	write(1, &c, 1);
}

int	main(int argc, char **argv)
{
	(void)argv;
	ft_putnbr(argc - 1);
	write(1, "\n", 1);
	return (0);
}
