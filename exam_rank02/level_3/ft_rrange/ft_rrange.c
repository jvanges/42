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
	int	size;
	int	i;

	size = end - start;
	if (size < 0)
		size = -size;
	size++;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	i = 0;
	while (i < size)
	{
		tab[i] = end;
		if (end < start)
			end++;
		else
			end--;
		i++;
	}
	return (tab);
}
