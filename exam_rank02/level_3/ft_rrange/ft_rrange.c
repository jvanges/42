/*
** ft_rrange.c
** Auteur : jvan-ges
** Alloue un tableau d'entiers de end à start (inclus) et le retourne.
*/

#include <stdlib.h>

/*
** Même logique que ft_range, mais chaque case reçoit end, qui est ensuite
** incrémenté ou décrémenté afin que le tableau se termine à start.
*/
int	*ft_rrange(int start, int end)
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
		tab[i] = end;
		if (end < start)
			end++;
		else if (end > start)
			end--;
		i++;
	}
	return (tab);
}
