/*
** tab_mult.c
** Auteur : jvan-ges
** Affiche la table de multiplication (de 1 à 9) du nombre passé en argument.
*/

#include <unistd.h>

/* printf n'est pas autorisé : affichage d'un entier via write. */
static void	ft_putnbr(int n)
{
	char	c;

	if (n >= 10)
		ft_putnbr(n / 10);
	c = (n % 10) + '0';
	write(1, &c, 1);
}

static int	ft_atoi(char *str)
{
	int	n;

	n = 0;
	while (*str >= '0' && *str <= '9')
		n = n * 10 + (*str++ - '0');
	return (n);
}

/* Table de multiplication classique : i x n = i * n, pour i de 1 à 9. */
int	main(int argc, char **argv)
{
	int	n;
	int	i;

	if (argc == 2)
	{
		n = ft_atoi(argv[1]);
		i = 1;
		while (i <= 9)
		{
			ft_putnbr(i);
			write(1, " x ", 3);
			ft_putnbr(n);
			write(1, " = ", 3);
			ft_putnbr(i * n);
			write(1, "\n", 1);
			i++;
		}
	}
	else
		write(1, "\n", 1);
	return (0);
}
