/*
** ft_itoa.c
** Auteur : jvan-ges
** Convertit un int en chaîne allouée (malloc), gère INT_MIN via un long.
*/

#include <stdlib.h>

/*
** Compte le nombre de caractères nécessaires : signe '-' compris si
** négatif, et au moins un chiffre (cas du zéro).
*/
static int	nb_len(long n)
{
	int	len;

	len = 1;
	if (n < 0)
	{
		len++;
		n = -n;
	}
	while (n >= 10)
	{
		n /= 10;
		len++;
	}
	return (len);
}

/*
** On passe par un long pour pouvoir prendre la valeur absolue de INT_MIN
** (-(-2147483648) déborde d'un int). Puis on remplit la chaîne de droite
** à gauche : chiffres puis signe éventuel.
*/
char	*ft_itoa(int nbr)
{
	long	n;
	int		len;
	char	*str;

	n = nbr;
	len = nb_len(n);
	str = (char *)malloc(sizeof(char) * (len + 1));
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
		str[--len] = (n % 10) + '0';
		n /= 10;
	}
	return (str);
}
