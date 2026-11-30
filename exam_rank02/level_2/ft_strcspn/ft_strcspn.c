/*
** ft_strcspn.c
** Auteur : jvan-ges
** Reproduit strcspn (man strcspn).
*/

#include <stddef.h>

/*
** strcspn renvoie la longueur du préfixe initial de s qui ne contient
** AUCUN caractère de reject. Pour chaque caractère de s, on le cherche
** dans reject ; dès qu'il y figure, on renvoie l'indice courant.
** Si aucun caractère de s n'est dans reject, on renvoie strlen(s).
*/
size_t	ft_strcspn(const char *s, const char *reject)
{
	size_t	i = 0;
	size_t	j;

	while (s[i])
	{
		j = 0;
		while (reject[j] && s[i] != reject[j])
			j++;
		if (reject[j])
			return (i);
		i++;
	}
	return (i);
}
