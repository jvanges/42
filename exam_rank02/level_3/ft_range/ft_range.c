/*
** ft_range.c
** Auteur : jvan-ges
** Alloue un tableau d'entiers de start à end (inclus) et le retourne.
*/

#include <stdlib.h>

/*
** Le tableau contient |end - start| + 1 cases. Chaque case reçoit start,
** qui est ensuite incrémenté ou décrémenté selon le sens de la plage.
*/
int	*ft_range(int start, int end)
{
	int	*tab;
	long	size = (long)end - start;
	long	i = 0;

	if (size < 0)
		size = -size;
	size++;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	while (i < size)
	{
		tab[i] = start;
		if (start < end)
			start++;
		else if (start > end)
			start--;
		i++;
	}
	return (tab);
}
