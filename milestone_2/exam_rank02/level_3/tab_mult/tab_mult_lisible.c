/*
** tab_mult_lisible.c
** Auteur : jvan-ges
** Affiche la table de multiplication (de 1 à 9) du nombre passé en argument.
*/

#include <unistd.h>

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

void	ft_putnbr(int n)
{
	char	c = n % 10 + '0';

	if (n > 9)
		ft_putnbr(n / 10);
	write(1, &c, 1);
}

int	main(int argc, char **argv)
{
	int	i = 1;

	if (argc == 2)
	{
		while (i <= 9)
		{
			ft_putnbr(i);
			write(1, " x ", 3);
			ft_putnbr(ft_atoi(argv[1]));
			write(1, " = ", 3);
			ft_putnbr(i * ft_atoi(argv[1]));
			write(1, "\n", 1);
			i++;
		}
	}
	else
		write(1, "\n", 1);
	return (0);
}
