#include <stdlib.h>

/*
** On mesure d'abord src pour allouer len + 1 octets, '\0' compris.
** La boucle de copie affecte chaque caractère avant de tester sa valeur :
** elle copie donc aussi le '\0' final, qui fait ensuite quitter la boucle.
** Le pointeur retourné devra être libéré par l'appelant avec free.
*/
char	*ft_strdup(char *src)
{
	char	*dup;
	size_t	len = 0;
	size_t	i = 0;

	while (src[len])
		len++;
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	while ((dup[i] = src[i]))
		i++;
	return (dup);
}
