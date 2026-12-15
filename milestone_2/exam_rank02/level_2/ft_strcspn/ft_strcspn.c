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
	size_t	s_index = 0;
	size_t	reject_index;

	while (s[s_index])
	{
		reject_index = 0;
		while (reject[reject_index])
		{
			if (s[s_index] == reject[reject_index])
				return (s_index);
			reject_index++;
		}
		s_index++;
	}
	return (s_index);
}
