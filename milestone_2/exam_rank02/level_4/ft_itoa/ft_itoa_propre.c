/*
** ft_itoa_propre.c
** Auteur : jvan-ges
** Convertit un int en chaîne allouée (malloc), gère INT_MIN via un long.
*/

#include <stdlib.h>

char	*ft_itoa(int nbr)
{
	long	n = nbr;
	int		len = 0;
	char	*str;

	if (nbr <= 0)
		len = 1;
	while (nbr != 0)
	{
		len++;
		nbr /= 10;
	}
	if (!(str = malloc(len + 1)))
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
		len--;
		str[len] = n % 10 + '0';
		n /= 10;
	}
	return (str);
}
