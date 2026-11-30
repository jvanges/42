/*
** print_hex.c
** Auteur : jvan-ges
** Affiche en hexadécimal (minuscules) un nombre positif passé en décimal.
*/

#include <unistd.h>

/* Affiche n en base 16 de manière récursive (chiffres de poids fort
** en premier). */
static void	ft_puthex(unsigned int n)
{
	char	*base = "0123456789abcdef";

	if (n >= 16)
		ft_puthex(n / 16);
	write(1, &base[n % 16], 1);
}

/* Conversion simple : le sujet garantit un nombre positif ou nul. */
static int	ft_atoi(char *str)
{
	int	n = 0;

	while (*str >= '0' && *str <= '9')
		n = n * 10 + (*str++ - '0');
	return (n);
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		ft_puthex((unsigned int)ft_atoi(argv[1]));
	write(1, "\n", 1);
	return (0);
}
