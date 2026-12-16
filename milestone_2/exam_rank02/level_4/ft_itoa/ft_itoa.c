/*
** ft_itoa.c
** Auteur : jvan-ges
** Convertit un int en chaîne allouée (malloc), gère INT_MIN via un long.
*/

#include <stdlib.h>

/*
** Compte les chiffres en divisant n par 10. La valeur initiale de len
** réserve une place pour le signe moins ou pour le chiffre zéro.
*/
static int	nb_len(long n)
{
	int	len = (n <= 0);

	while (n != 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

/*
** Le long permet de prendre la valeur absolue de INT_MIN sans débordement.
** La chaîne est remplie de droite à gauche, chaque étape étant séparée.
*/
char	*ft_itoa(int nbr)
{
	long	n = nbr;
	int		len = nb_len(n);
	int		digit;
	char	*str = malloc(len + 1);

	if (!str)
		return (NULL);
	str[len] = '\0';
	if (n < 0)
	{
		str[0] = '-';
		n = -n;
	}
	if (n == 0)
		str[0] = '0';
	while (n > 0)
	{
		digit = n % 10;
		len--;
		str[len] = digit + '0';
		n /= 10;
	}
	return (str);
}
