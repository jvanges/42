/*
** flood_fill.c
** Auteur : jvan-ges
** Parcours en profondeur itératif utilisant une pile allouée dynamiquement.
*/

#include "../flood_fill.h"
#include <stdlib.h>

void	flood_fill(char **tab, t_point size, t_point begin)
{
	t_point	*pile;
	t_point	courant;
	char	cible;
	int		hauteur;

	cible = tab[begin.y][begin.x];
	if (cible == 'F')
		return ;
	pile = malloc(sizeof(*pile) * (size.x * size.y * 4 + 1));
	if (!pile)
		return ;
	hauteur = 0;
	pile[hauteur++] = begin;
	while (hauteur > 0)
	{
		courant = pile[--hauteur];
		if (courant.x < 0 || courant.x >= size.x
			|| courant.y < 0 || courant.y >= size.y)
			continue ;
		if (tab[courant.y][courant.x] != cible)
			continue ;
		tab[courant.y][courant.x] = 'F';
		pile[hauteur++] = (t_point){courant.x - 1, courant.y};
		pile[hauteur++] = (t_point){courant.x + 1, courant.y};
		pile[hauteur++] = (t_point){courant.x, courant.y - 1};
		pile[hauteur++] = (t_point){courant.x, courant.y + 1};
	}
	free(pile);
}
