/*
** ft_atoi.c
** Auteur : jvan-ges
** Reproduit atoi : convertit une chaîne en int.
*/

/*
** Trois étapes, comme le atoi standard :
** 1. sauter les espaces blancs (isspace : espace, \t, \n, \v, \f, \r) ;
** 2. lire un éventuel signe unique, '+' ou '-' ;
** 3. accumuler les chiffres tant qu'il y en a (résultat = r * 10 + chiffre).
** Le premier caractère non numérique met fin à la conversion.
*/
int	ft_atoi(const char *str)
{
	int	result;
	int	sign;
	int	i;

	i = 0;
	while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
		i++;
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	result = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}
