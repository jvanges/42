/*
** add_prime_sum_explicite.c
** Auteur : jvan-ges
** Affiche la somme des nombres premiers <= à l'argument (0 sinon).
*/

#include <unistd.h>

int	ft_atoi(char *s)
{
	int	n = 0;
	int	sign = 1;

	if (*s == '-')
	{
		sign = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		n = n * 10 + (*s - '0');
		s++;
	}
	return (n * sign);
}

void	ft_putnbr_long(long n)
{
	char	c = n % 10 + '0';

	if (n > 9)
		ft_putnbr_long(n / 10);
	write(1, &c, 1);
}

int	is_prime(int n)
{
	int	i = 2;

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

void	add_prime_sum(char *s)
{
	int		n = ft_atoi(s);
	long	sum = 0;

	while (n > 1)
	{
		if (is_prime(n))
			sum += n;
		n--;
	}
	ft_putnbr_long(sum);
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		add_prime_sum(argv[1]);
	else
		write(1, "0", 1);
	write(1, "\n", 1);
	return (0);
}
