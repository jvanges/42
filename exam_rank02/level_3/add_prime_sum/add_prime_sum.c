/*
** add_prime_sum.c
** Auteur : jvan-ges
** Affiche la somme des nombres premiers <= à l'argument (0 sinon).
*/

#include <unistd.h>

/* Affiche un long en décimal avec write (la somme peut dépasser un int). */
static void	ft_putnbr_long(long n)
{
	char	c;

	if (n >= 10)
		ft_putnbr_long(n / 10);
	c = (n % 10) + '0';
	write(1, &c, 1);
}

/*
** Teste la primalité par division : il suffit de vérifier les diviseurs
** jusqu'à la racine carrée de n (i * i <= n).
*/
static int	is_prime(int n)
{
	int	i;

	if (n < 2)
		return (0);
	i = 2;
	while (i * i <= n)
	{
		if (n % i == 0)
			return (0);
		i++;
	}
	return (1);
}

/*
** Convertit la chaîne en entier strictement positif.
** Retourne -1 si la chaîne est vide ou contient autre chose que des chiffres.
*/
static int	ft_atoi_pos(char *str)
{
	int	n;
	int	i;

	if (!str[0])
		return (-1);
	n = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		n = n * 10 + (str[i] - '0');
		i++;
	}
	return (n);
}

int	main(int argc, char **argv)
{
	int		n;
	int		i;
	long	sum;

	sum = 0;
	if (argc == 2)
	{
		n = ft_atoi_pos(argv[1]);
		if (n > 0)
		{
			i = 2;
			while (i <= n)
			{
				if (is_prime(i))
					sum += i;
				i++;
			}
		}
	}
	ft_putnbr_long(sum);
	write(1, "\n", 1);
	return (0);
}
