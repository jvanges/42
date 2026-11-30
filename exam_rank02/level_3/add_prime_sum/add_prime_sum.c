/*
** add_prime_sum.c
** Auteur : jvan-ges
** Affiche la somme des nombres premiers <= à l'argument (0 sinon).
*/

#include <unistd.h>

/* Affiche un long en décimal avec write (la somme peut dépasser un int). */
void	ft_putnbr_long(long n)
{
	char	c;

	c = n % 10 + '0';
	if (n >= 10)
		ft_putnbr_long(n / 10);
	write(1, &c, 1);
}

/*
** Teste la primalité par division : il suffit de vérifier les diviseurs
** jusqu'à la racine carrée de n (i * i <= n).
*/
int	is_prime(int n)
{
	int	i;

	i = 2;
	if (n < 2)
		return (0);
	while (i * i <= n)
	{
		if (n % i == 0)
			return (0);
		i++;
	}
	return (1);
}

/*
** La conversion est intégrée au main : seuls les arguments entièrement
** composés de chiffres sont acceptés. Si un autre caractère est rencontré,
** sum reste nul. Sinon, on additionne les nombres premiers jusqu'à n.
*/
int	main(int argc, char **argv)
{
	int		n;
	int		i;
	int		j;
	long	sum;

	sum = 0;
	if (argc == 2)
	{
		n = 0;
		j = 0;
		while (argv[1][j] >= '0' && argv[1][j] <= '9')
		{
			n = n * 10 + argv[1][j] - '0';
			j++;
		}
		if (argv[1][j] == '\0')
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
