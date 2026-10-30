/*
** ft_atoi_base.c
** Auteur : jvan-ges
** Convertit une chaîne en base str_base (2 à 16) vers un int décimal.
*/

/*
** Renvoie la valeur numérique d'un caractère hexadécimal,
** ou -1 si le caractère n'est pas un chiffre valide.
*/
static int	char_value(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

/*
** Le signe '-' n'est pris en compte qu'en premier caractère.
** On s'arrête dès qu'un caractère n'appartient pas à la base demandée
** (valeur >= str_base ou caractère invalide), comme le ferait atoi.
*/
int	ft_atoi_base(const char *str, int str_base)
{
	int	i;
	int	sign;
	int	result;
	int	value;

	i = 0;
	sign = 1;
	result = 0;
	if (str_base < 2 || str_base > 16)
		return (0);
	if (str[i] == '-')
	{
		sign = -1;
		i++;
	}
	while (str[i])
	{
		value = char_value(str[i]);
		if (value < 0 || value >= str_base)
			break ;
		result = result * str_base + value;
		i++;
	}
	return (result * sign);
}
