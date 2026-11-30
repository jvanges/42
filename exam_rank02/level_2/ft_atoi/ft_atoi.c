/*
** ft_atoi.c
** Auteur : jvan-ges
** Reproduit atoi : convertit une chaîne en int.
*/

/*
** Trois étapes, comme le atoi standard :
** 1. sauter les espaces blancs (isspace : espace, \t, \n, \v, \f, \r) ;
** 2. lire un éventuel signe unique, '+' ou '-' ;
** 3. accumuler les chiffres en négatif (résultat = r * 10 - chiffre) ;
**    cela permet de représenter INT_MIN sans débordement intermédiaire.
** Le premier caractère non numérique met fin à la conversion.
*/
int	ft_atoi(const char *str)
{
	int	result = 0;
	int	sign = 1;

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
		result = result * 10 - (*str - '0');
		str++;
	}
	if (sign == 1)
		return (-result);
	return (result);
}
