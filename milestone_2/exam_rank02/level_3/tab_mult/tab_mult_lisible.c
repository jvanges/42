/*
** tab_mult_lisible.c
** Auteur : jvan-ges
** Affiche la table de multiplication (de 1 à 9) du nombre passé en argument.
*/

#include <unistd.h>

/*
** Trois étapes, comme le atoi standard :
** 1. sauter les espaces blancs (isspace : espace, \t, \n, \v, \f, \r) ;
** 2. lire un éventuel signe unique, '+' ou '-' ;
** 3. accumuler les chiffres dans un long afin de représenter INT_MIN sans
**    débordement intermédiaire, puis appliquer le signe au retour.
** Le premier caractère non numérique met fin à la conversion.
*/
int	ft_atoi(const char *str)
{
	long	res = 0;
	int		sign = 1;

	while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		res = res * 10 + (*str - '0');
		str++;
	}
	return (res * sign);
}

/* Affiche un entier via write, les chiffres de poids fort en premier. */
void	ft_putnbr(int n)
{
	char	c = n % 10 + '0';

	if (n > 9)
		ft_putnbr(n / 10);
	write(1, &c, 1);
}

/*
** Le main convertit l'argument avec ft_atoi, puis affiche les neuf lignes
** i x n = i * n. Sans argument, il affiche un simple retour à la ligne.
*/
int	main(int argc, char **argv)
{
	if (argc == 2)
	{
		int	n = ft_atoi(argv[1]);
		int	i = 1;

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
