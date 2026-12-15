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
	size_t	s_index = 0;
	size_t	accept_index;

	while (s[s_index])
	{
		accept_index = 0;
		while (accept[accept_index])
		{
			if (s[s_index] == accept[accept_index])
				break ;
			accept_index++;
		}
		if (!accept[accept_index])
			return (s_index);
		s_index++;
	}
	return (s_index);
}
