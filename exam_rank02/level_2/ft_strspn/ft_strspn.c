/*
** ft_strspn.c
** Auteur : jvan-ges
** Reproduit strspn (man strspn).
*/

#include <stddef.h>

/*
** strspn renvoie la longueur du préfixe initial de s composé UNIQUEMENT
** de caractères présents dans accept. Pour chaque caractère de s, on le
** cherche dans accept ; dès qu'il en est absent, on renvoie l'indice
** courant. Si tout s est dans accept, on renvoie strlen(s).
*/
size_t	ft_strspn(const char *s, const char *accept)
{
	size_t	i;
	size_t	j;
	int		found;

	i = 0;
	while (s[i])
	{
		found = 0;
		j = 0;
		while (accept[j])
		{
			if (s[i] == accept[j])
				found = 1;
			j++;
		}
		if (!found)
			return (i);
		i++;
	}
	return (i);
}
