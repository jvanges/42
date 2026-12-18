/*
** print_hex_explicite.c
** Auteur : jvan-ges
** Affiche en hexadécimal (minuscules) un nombre positif passé en décimal.
*/

#include <unistd.h>

/*
** Trois étapes, comme le atoi standard :
** 1. sauter les espaces blancs (isspace : espace, \t, \n, \v, \f, \r) ;
** 2. lire un éventuel signe unique, '+' ou '-' ;
** 3. accumuler les chiffres dans un long afin de représenter INT_MIN sans
** débordement intermédiaire, puis appliquer le signe au retour.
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

/*
** Affiche n en base 16 de manière récursive : les chiffres de poids fort
** sont écrits avant le chiffre courant. L'appel avec zéro affiche bien 0.
*/
void	ft_puthex(unsigned int n)
{
	char	*base = "0123456789abcdef";

	if (n >= 16)
		ft_puthex(n / 16);
	write(1, &base[n % 16], 1);
}

/*
** Le main convertit argv[1] avec ft_atoi, puis affiche le résultat en
** hexadécimal. Sans argument unique, il n'affiche que le retour à la ligne.
*/
int	main(int argc, char **argv)
{
	if (argc == 2)
		ft_puthex(ft_atoi(argv[1]));
	write(1, "\n", 1);
	return (0);
}
