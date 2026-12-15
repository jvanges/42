#include <stdlib.h>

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
