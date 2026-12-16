/*
** ft_split_compact.c
** Auteur : jvan-ges
** Découpe une chaîne en mots avec une seule fonction.
*/

#include <stdlib.h>

char	**ft_split(char *s)
{
	char	**t;
	char	*b;
	int		n = 0;
	int		i = 0;
	int		j;

	while (s[n])
		n++;
	if (!(t = malloc(sizeof(*t) * (n / 2 + 2))))
		return (NULL);
	while (*s)
	{
		while (*s == 32 || *s == 9 || *s == 10)
			s++;
		if (!*s)
			break ;
		b = s;
		while (*s && *s != 32 && *s != 9 && *s != 10)
			s++;
		if (!(t[i] = malloc(s - b + 1)))
			return (NULL);
		j = 0;
		while (b < s)
			t[i][j++] = *b++;
		t[i++][j] = '\0';
	}
	t[i] = NULL;
	return (t);
}
