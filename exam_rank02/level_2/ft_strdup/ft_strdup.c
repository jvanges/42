/*
** ft_strdup.c
** Auteur : jvan-ges
** Reproduit strdup (man strdup) : duplique une chaîne avec malloc.
*/

#include <stdlib.h>

/*
** On mesure la longueur de src, on alloue len + 1 octets (place pour le
** '\0'), puis on recopie la chaîne caractère par caractère en terminant
** par le '\0'. Le pointeur retourné devra être libéré par l'appelant.
*/
char	*ft_strdup(char *src)
{
	char	*dup;
	int		len;
	int		i;

	len = 0;
	while (src[len])
		len++;
	dup = malloc(sizeof(char) * (len + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = src[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}
