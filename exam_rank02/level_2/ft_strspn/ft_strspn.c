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
	size_t	i = 0;
	size_t	j;

	while (s[i])
	{
		j = 0;
		while (accept[j] && s[i] != accept[j])
			j++;
		if (!accept[j])
			return (i);
		i++;
	}
	return (i);
}
