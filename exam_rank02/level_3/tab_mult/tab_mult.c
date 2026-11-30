/*
** tab_mult.c
** Auteur : jvan-ges
** Affiche la table de multiplication (de 1 à 9) du nombre passé en argument.
*/

#include <unistd.h>

/* Affiche un entier via write, les chiffres de poids fort en premier. */
void	ft_putnbr(int n)
{
	char	c;

	if (n >= 10)
		ft_putnbr(n / 10);
	c = n % 10 + '0';
	write(1, &c, 1);
}

/*
** Le main convertit directement les chiffres décimaux de argv[1], puis
** affiche les neuf lignes i x n = i * n. Sans argument, il affiche un
** simple retour à la ligne.
*/
int	main(int argc, char **argv)
{
	int	n;
	int	i;

	if (argc == 2)
	{
		n = 0;
		while (*argv[1] >= '0' && *argv[1] <= '9')
			n = n * 10 + (*argv[1]++ - '0');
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
