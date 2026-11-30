/*
** ft_range.c
** Auteur : jvan-ges
** Alloue un tableau d'entiers de start à end (inclus) et le retourne.
*/

#include <stdlib.h>

/*
** Le tableau contient |end - start| + 1 cases ; il est rempli en partant
** de start et en montant ou descendant selon le sens de la plage.
*/
int	*ft_range(int start, int end)
{
	int	*tab;
	int	size;
	int	i = 0;
	int	step = 1;

	if (start <= end)
		size = end - start + 1;
	else
		size = start - end + 1;
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (NULL);
	if (start > end)
		step = -1;
	while (i < size)
	{
		tab[i] = start + i * step;
		i++;
	}
	return (tab);
}
