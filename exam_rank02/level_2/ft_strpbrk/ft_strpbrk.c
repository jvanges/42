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
	const char	*p;

	while (*s1)
	{
		p = s2;
		while (*p)
		{
			if (*s1 == *p)
				return ((char *)s1);
			p++;
		}
		s1++;
	}
	return (0);
}
