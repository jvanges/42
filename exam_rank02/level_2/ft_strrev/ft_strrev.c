/*
** ft_strrev.c
** Auteur : jvan-ges
** Inverse une chaîne sur place et la renvoie.
*/

/*
** Inversion en place avec deux indices : un qui part du début, un autre
** de la fin. On échange les caractères jusqu'à ce que les indices se
** croisent. Le renvoi du même pointeur est demandé par le sujet.
*/
char	*ft_strrev(char *str)
{
	int		i = 0;
	int		len = 0;
	char	tmp;

	while (str[len])
		len++;
	while (i < len / 2)
	{
		tmp = str[i];
		str[i] = str[len - 1 - i];
		str[len - 1 - i] = tmp;
		i++;
	}
	return (str);
}
