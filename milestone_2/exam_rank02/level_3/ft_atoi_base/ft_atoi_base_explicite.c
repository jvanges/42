/*
** ft_atoi_base_explicite.c
** Auteur : jvan-ges
** Convertit une chaîne en base str_base (2 à 16) vers un int décimal.
*/

/*
** Les tables lower et upper associent chaque position à un chiffre de la base.
** Pour chaque caractère, on cherche sa valeur dans ces tables, puis on arrête
** la conversion si le caractère n'appartient pas à la base demandée.
*/
int	ft_atoi_base(const char *str, int str_base)
{
	const char	*lower = "0123456789abcdef";
	const char	*upper = "0123456789ABCDEF";
	long		res = 0;
	int			sign = 1;
	int			digit;

	if (str_base < 2 || str_base > 16)
		return (0);
	while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str)
	{
		digit = 0;
		while (digit < str_base)
		{
			if (*str == lower[digit] || *str == upper[digit])
				break ;
			digit++;
		}
		if (digit == str_base)
			break ;
		res = res * str_base + digit;
		str++;
	}
	return (res * sign);
}
