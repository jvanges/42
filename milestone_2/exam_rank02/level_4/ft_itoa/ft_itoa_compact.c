/*
** ft_itoa_compact.c
** Auteur : jvan-ges
** Convertit un int en chaîne allouée avec une seule fonction.
*/

#include <stdlib.h>

char	*ft_itoa(int nbr)
{
	long	n = nbr;
	int		len = (nbr <= 0);
	char	*str;

	while (nbr != 0)
	{
		len++;
		nbr /= 10;
	}
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	str[0] = '0';
	if (n < 0)
	{
		str[0] = '-';
		n = -n;
	}
	while (n > 0)
	{
		str[--len] = n % 10 + '0';
		n /= 10;
	}
	return (str);
}
