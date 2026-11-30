/*
** ft_strdup_pointer.c
** auteur : jvan-ges
** Version par pointeurs, fournie en plus de la version principale.
*/

#include <stdlib.h>

char	*ft_strdup(char *src)
{
	char	*dup;
	char	*dest;
	int		len = 0;

	while (src[len])
		len++;
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	dest = dup;
	while (*src)
		*dest++ = *src++;
	*dest = '\0';
	return (dup);
}
