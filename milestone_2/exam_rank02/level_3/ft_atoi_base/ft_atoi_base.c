/*
** ft_atoi_base.c
** Auteur : jvan-ges
** Convertit une chaîne en base str_base (2 à 16) vers un int décimal.
*/

/*
** Le signe '-' n'est pris en compte qu'en premier caractère. Chaque chiffre
** est converti directement dans la boucle ; on s'arrête dès qu'un caractère
** est invalide ou ne fait pas partie de la base demandée, comme avec atoi.
*/
int	ft_atoi_base(const char *str, int str_base)
{
	int	sign = 1;
	int	result = 0;
	int	value;
	if (str_base < 2 || str_base > 16)
		return (0);
	if (*str == '-')
	{
		sign = -1;
		str++;
	}
	while (*str)
	{
		if (*str >= '0' && *str <= '9')
			value = *str - '0';
		else if (*str >= 'a' && *str <= 'f')
			value = *str - 'a' + 10;
		else if (*str >= 'A' && *str <= 'F')
			value = *str - 'A' + 10;
		else
			break ;
		if (value >= str_base)
			break ;
		result = result * str_base - value;
		str++;
	}
	if (sign == 1)
		return (-result);
	return (result);
}
