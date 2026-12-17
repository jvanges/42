/*
** flood_fill_recursif.c
** Auteur : jvan-ges
** Parcours en profondeur récursif utilisant uniquement la fonction demandée.
*/

#include "flood_fill.h"

void	flood_fill(char **tab, t_point size, t_point begin)
{
	char	cible;

	if (begin.x < 0 || begin.x >= size.x || begin.y < 0 || begin.y >= size.y)
		return ;
	cible = tab[begin.y][begin.x];
	if (cible == 'F')
		return ;
	tab[begin.y][begin.x] = 'F';
	if (begin.x > 0 && tab[begin.y][begin.x - 1] == cible)
		flood_fill(tab, size, (t_point){begin.x - 1, begin.y});
	if (begin.x + 1 < size.x && tab[begin.y][begin.x + 1] == cible)
		flood_fill(tab, size, (t_point){begin.x + 1, begin.y});
	if (begin.y > 0 && tab[begin.y - 1][begin.x] == cible)
		flood_fill(tab, size, (t_point){begin.x, begin.y - 1});
	if (begin.y + 1 < size.y && tab[begin.y + 1][begin.x] == cible)
		flood_fill(tab, size, (t_point){begin.x, begin.y + 1});
}
