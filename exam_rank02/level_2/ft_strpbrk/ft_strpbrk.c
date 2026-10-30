/*
** ft_strpbrk.c
** Auteur : jvan-ges
** Reproduit strpbrk (man strpbrk).
*/

/*
** strpbrk renvoie un pointeur sur la première occurrence dans s1 d'un
** caractère quelconque présent dans s2, ou NULL s'il n'y en a aucune.
** Double boucle : pour chaque caractère de s1, on teste tous ceux de s2.
*/
char	*ft_strpbrk(const char *s1, const char *s2)
{
	int	i;
	int	j;

	i = 0;
	while (s1[i])
	{
		j = 0;
		while (s2[j])
		{
			if (s1[i] == s2[j])
				return ((char *)&s1[i]);
			j++;
		}
		i++;
	}
	return (0);
}
