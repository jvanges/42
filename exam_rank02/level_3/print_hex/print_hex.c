/*
** print_hex.c
** Auteur : jvan-ges
** Affiche en hexadécimal (minuscules) un nombre positif passé en décimal.
*/

#include <unistd.h>

/*
** Affiche n en base 16 de manière récursive : les chiffres de poids fort
** sont écrits avant le chiffre courant. L'appel avec zéro affiche bien 0.
*/
void	ft_puthex(unsigned int n)
{
	char	*base;

	base = "0123456789abcdef";
	if (n >= 16)
		ft_puthex(n / 16);
	write(1, &base[n % 16], 1);
}

/*
** Le main convertit directement les chiffres décimaux en avançant dans
** argv[1], puis transmet l'entier non signé obtenu à ft_puthex.
*/
int	main(int argc, char **argv)
{
	unsigned int	n;

	if (argc == 2)
	{
		n = 0;
		while (*argv[1] >= '0' && *argv[1] <= '9')
			n = n * 10 + (*argv[1]++ - '0');
		ft_puthex(n);
	}
	write(1, "\n", 1);
	return (0);
}
