#include <stdlib.h>

char	*ft_strdup(char *src)
{
	int		i = 0;
	char	*dup;

	while (src[i])
		i++;
	if (!(dup = malloc(i + 1)))
		return (NULL);
	i = 0;
	while ((dup[i] = src[i]))
		i++;
	return (dup);
}
