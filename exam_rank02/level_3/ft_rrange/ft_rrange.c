/*
** ft_rrange.c
** Auteur : jvan-ges
** Alloue un tableau d'entiers de end à start (inclus) et le retourne.
*/

#include <stdlib.h>

/*
** Même logique que ft_range, mais le tableau commence à end et se termine
** à start : le sens du remplissage est inversé.
*/
int	*ft_rrange(int start, int end)
{
	int	*tab;
	int	size;
	int	i;
	int	step;

	if (start <= end)
		size = end - start + 1;
	else
		size = start - end + 1;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	step = -1;
	if (start > end)
		step = 1;
	i = 0;
	while (i < size)
	{
		tab[i] = end + i * step;
		i++;
	}
	return (tab);
}
